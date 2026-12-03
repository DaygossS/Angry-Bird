#include "pch.h"
#include "ghost_trajectory.h"

#include <array>
#include <deque>

#include <cyclone/body.h>
#include <cyclone/collide_fine.h>
#include <cyclone/contacts.h>

namespace siege_lab
{

namespace
{
constexpr int kGhostContacts = 16;

void SetupGhostBody(cyclone::RigidBody& _body, const GhostShot& _shot)
{
  _body.setMass(1.0f);
  cyclone::Matrix3 inertia;
  inertia.setInertiaTensorCoeffs(1.0f, 1.0f, 1.0f);
  _body.setInertiaTensor(inertia);
  _body.setDamping(1.0f, 1.0f);
  _body.setAcceleration(_shot.acceleration);
  _body.setPosition(_shot.start);
  _body.setOrientation(1.0f, 0.0f, 0.0f, 0.0f);
  _body.setVelocity(_shot.velocity);
  _body.setRotation(cyclone::Vector3());
  _body.setCanSleep(false);
  _body.setAwake(true);
  _body.calculateDerivedData();
}

void SetupObstacle(cyclone::RigidBody& _body, cyclone::CollisionBox& _box,
                   const GhostObstacle& _obstacle)
{
  _body.setInverseMass(0.0f);
  _body.setPosition(_obstacle.position);
  _body.setOrientation(_obstacle.orientation);
  _body.calculateDerivedData();
  _box.body = &_body;
  _box.halfSize = _obstacle.half_size;
  _box.calculateInternals();
}
}  // namespace

GhostResult PredictUntilContact(const GhostShot& _shot,
                                const std::vector<GhostObstacle>& _obstacles,
                                bool _with_ground)
{
  cyclone::RigidBody ghost;
  SetupGhostBody(ghost, _shot);
  cyclone::CollisionSphere sphere;
  sphere.body = &ghost;
  sphere.radius = _shot.radius;
  // deque : les adresses des corps ne bougent pas quand on en ajoute
  std::deque<cyclone::RigidBody> bodies(_obstacles.size());
  std::deque<cyclone::CollisionBox> boxes(_obstacles.size());
  for (std::size_t i = 0; i < _obstacles.size(); ++i)
  {
    SetupObstacle(bodies[i], boxes[i], _obstacles[i]);
  }
  cyclone::CollisionPlane ground;
  ground.direction = cyclone::Vector3(0.0f, 1.0f, 0.0f);
  ground.offset = 0.0f;
  std::array<cyclone::Contact, kGhostContacts> contacts;
  cyclone::CollisionData data;
  data.contactArray = contacts.data();
  data.friction = 0.0f;
  data.restitution = 0.0f;
  data.tolerance = 0.0f;
  GhostResult result;
  result.points.push_back(ghost.getPosition());
  for (int step = 1; step <= _shot.max_steps && !result.hit; ++step)
  {
    ghost.integrate(_shot.dt);
    sphere.calculateInternals();
    result.points.push_back(ghost.getPosition());
    data.reset(kGhostContacts);
    for (const cyclone::CollisionBox& box : boxes)
    {
      cyclone::CollisionDetector::boxAndSphere(box, sphere, &data);
    }
    const unsigned before_ground = data.contactCount;
    if (_with_ground)
    {
      cyclone::CollisionDetector::sphereAndHalfSpace(sphere, ground, &data);
    }
    result.hit = data.contactCount > 0;
    result.hit_ground = data.contactCount > before_ground
                        && before_ground == 0;
    result.hit_step = result.hit ? step : 0;
  }
  return result;
}

}  // namespace siege_lab
