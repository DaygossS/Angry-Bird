#include "pch.h"
#include "physics_world.h"

#include <algorithm>
#include <cmath>

namespace siege_lab
{

namespace
{
constexpr float kFriction = 0.5f;
constexpr float kRestitution = 0.0f;
constexpr float kTolerance = 0.1f;
constexpr unsigned kSolverIterations = 100;

// Vitesse du point de contact sur un corps (nulle pour le sol)
cyclone::Vector3 PointVelocity(const cyclone::RigidBody* _body,
                               const cyclone::Vector3& _point)
{
  if (_body == nullptr)
  {
    return cyclone::Vector3();
  }
  const cyclone::Vector3 offset = _point - _body->getPosition();
  return _body->getVelocity() + _body->getRotation() % offset;
}

bool IsStatic(const cyclone::RigidBody* _body)
{
  return _body == nullptr || _body->getInverseMass() <= 0.0f;
}
}  // namespace

PhysicsWorld::PhysicsWorld()
    : m_resolver(kSolverIterations, 0.01f, 0.01f)
{
  m_resolver.setIterations(kSolverIterations, kSolverIterations);
  m_ground.direction = cyclone::Vector3(0.0f, 1.0f, 0.0f);
  m_ground.offset = 0.0f;
  m_data.contactArray = m_contacts.data();
  m_data.friction = kFriction;
  m_data.restitution = kRestitution;
  m_data.tolerance = kTolerance;
  m_data.reset(kMaxContacts);
}

void PhysicsWorld::RegisterSphere(EntityId _id, cyclone::RigidBody* _body,
                                  cyclone::CollisionSphere* _sphere)
{
  m_registrations.push_back({_id, _body, _sphere, nullptr});
}

void PhysicsWorld::RegisterBox(EntityId _id, cyclone::RigidBody* _body,
                               cyclone::CollisionBox* _box)
{
  m_registrations.push_back({_id, _body, nullptr, _box});
}

void PhysicsWorld::UnregisterObject(EntityId _id)
{
  m_registrations.erase(
      std::remove_if(m_registrations.begin(), m_registrations.end(),
                     [_id](const Registration& _registration) {
                       return _registration.id == _id;
                     }),
      m_registrations.end());
}

void PhysicsWorld::Reset()
{
  m_registrations.clear();
  m_snapshots.clear();
  m_event_generator.Reset();
  m_step_count = 0;
}

void PhysicsWorld::Step(float _dt)
{
  // 1. mouvement, 2. détection, 3. résolution, 4. événements
  Integrate(_dt);
  DetectContacts();
  ResolveContacts(_dt);
  m_dispatcher.Publish(m_event_generator.Generate(m_snapshots));
  ++m_step_count;
}

void PhysicsWorld::Integrate(float _dt)
{
  for (const Registration& registration : m_registrations)
  {
    if (!IsStatic(registration.body))
    {
      registration.body->integrate(_dt);
    }
  }
  for (const Registration& registration : m_registrations)
  {
    if (registration.sphere != nullptr)
    {
      registration.sphere->calculateInternals();
    }
    else
    {
      registration.box->calculateInternals();
    }
  }
}

void PhysicsWorld::DetectContacts()
{
  m_data.reset(kMaxContacts);
  m_snapshots.clear();
  for (std::size_t i = 0; i < m_registrations.size(); ++i)
  {
    DetectWithGround(m_registrations[i]);
    for (std::size_t j = i + 1; j < m_registrations.size(); ++j)
    {
      DetectPair(m_registrations[i], m_registrations[j]);
    }
  }
}

void PhysicsWorld::DetectWithGround(const Registration& _object)
{
  // Un objet fixe posé au sol ne crée pas de contact (cage, test CA06)
  if (IsStatic(_object.body) || !m_data.hasMoreContacts())
  {
    return;
  }
  const unsigned first = m_data.contactCount;
  if (_object.sphere != nullptr)
  {
    cyclone::CollisionDetector::sphereAndHalfSpace(*_object.sphere,
                                                   m_ground, &m_data);
  }
  else
  {
    cyclone::CollisionDetector::boxAndHalfSpace(*_object.box, m_ground,
                                                &m_data);
  }
  RecordContacts(_object.id, kGroundId, first);
}

void PhysicsWorld::DetectPair(const Registration& _a, const Registration& _b)
{
  if ((IsStatic(_a.body) && IsStatic(_b.body)) || !m_data.hasMoreContacts())
  {
    return;
  }
  const unsigned first = m_data.contactCount;
  using cyclone::CollisionDetector;
  if (_a.sphere != nullptr && _b.sphere != nullptr)
  {
    CollisionDetector::sphereAndSphere(*_a.sphere, *_b.sphere, &m_data);
  }
  else if (_a.box != nullptr && _b.box != nullptr)
  {
    CollisionDetector::boxAndBox(*_a.box, *_b.box, &m_data);
  }
  else if (_a.box != nullptr)
  {
    CollisionDetector::boxAndSphere(*_a.box, *_b.sphere, &m_data);
  }
  else
  {
    CollisionDetector::boxAndSphere(*_b.box, *_a.sphere, &m_data);
  }
  RecordContacts(_a.id, _b.id, first);
}

void PhysicsWorld::RecordContacts(EntityId _a, EntityId _b, unsigned _first)
{
  // Copie AVANT la résolution : la vitesse de choc est encore intacte
  for (unsigned i = _first; i < m_data.contactCount; ++i)
  {
    const cyclone::Contact& contact = m_contacts[i];
    const cyclone::Vector3 relative =
        PointVelocity(contact.body[0], contact.contactPoint)
        - PointVelocity(contact.body[1], contact.contactPoint);
    // Valeur absolue : le sens de la normale dépend du détecteur
    const float closing = std::abs(static_cast<float>(
        relative.scalarProduct(contact.contactNormal)));
    m_snapshots.push_back({_a, _b, contact.contactPoint,
                           contact.contactNormal, closing});
  }
}

void PhysicsWorld::ResolveContacts(float _dt)
{
  if (m_data.contactCount > 0)
  {
    m_resolver.resolveContacts(m_contacts.data(), m_data.contactCount, _dt);
  }
  for (const Registration& registration : m_registrations)
  {
    if (!IsStatic(registration.body))
    {
      registration.body->calculateDerivedData();
    }
  }
}

bool PhysicsWorld::IsRegistered(EntityId _id) const
{
  return std::any_of(m_registrations.begin(), m_registrations.end(),
                     [_id](const Registration& _registration) {
                       return _registration.id == _id;
                     });
}

int PhysicsWorld::GetRegistrationCount() const
{
  return static_cast<int>(m_registrations.size());
}

int PhysicsWorld::GetStepCount() const
{
  return m_step_count;
}

bool PhysicsWorld::IsQuiet(float _max_speed) const
{
  return std::all_of(
      m_registrations.begin(), m_registrations.end(),
      [_max_speed](const Registration& _registration) {
        const cyclone::RigidBody* body = _registration.body;
        return IsStatic(body) || !body->getAwake()
               || body->getVelocity().magnitude() < _max_speed;
      });
}

const std::vector<ContactSnapshot>& PhysicsWorld::GetLastContacts() const
{
  return m_snapshots;
}

CollisionEventDispatcher& PhysicsWorld::GetDispatcher()
{
  return m_dispatcher;
}

}  // namespace siege_lab
