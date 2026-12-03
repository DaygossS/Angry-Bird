#ifndef SIEGE_LAB_PHYSICS_WORLD_H_
#define SIEGE_LAB_PHYSICS_WORLD_H_

#include <array>
#include <vector>

#include <cyclone/body.h>
#include <cyclone/collide_fine.h>
#include <cyclone/contacts.h>

#include "collision_events.h"
#include "entity_id.h"

namespace siege_lab
{

inline constexpr int kMaxContacts = 512;
inline constexpr EntityId kGroundId{-2, 0};

// Le seul endroit qui fait avancer la physique (énoncé M6, M7).
// Il EMPRUNTE les corps et les formes : c'est SceneObjects qui les possède.
class PhysicsWorld
{
 public:
  PhysicsWorld();

  void RegisterSphere(EntityId _id, cyclone::RigidBody* _body,
                      cyclone::CollisionSphere* _sphere);
  void RegisterBox(EntityId _id, cyclone::RigidBody* _body,
                   cyclone::CollisionBox* _box);
  void UnregisterObject(EntityId _id);
  void Reset();

  // Un pas complet : intégrer, détecter, résoudre, publier les événements
  void Step(float _dt);

  bool IsRegistered(EntityId _id) const;
  int GetRegistrationCount() const;
  int GetStepCount() const;
  // Plus aucun corps ne bouge plus vite que _max_speed
  bool IsQuiet(float _max_speed) const;
  const std::vector<ContactSnapshot>& GetLastContacts() const;
  CollisionEventDispatcher& GetDispatcher();

 private:
  struct Registration
  {
    EntityId id;
    cyclone::RigidBody* body = nullptr;
    cyclone::CollisionSphere* sphere = nullptr;
    cyclone::CollisionBox* box = nullptr;
  };

  void Integrate(float _dt);
  void DetectContacts();
  void DetectWithGround(const Registration& _object);
  void DetectPair(const Registration& _a, const Registration& _b);
  void RecordContacts(EntityId _a, EntityId _b, unsigned _first);
  void ResolveContacts(float _dt);

  std::vector<Registration> m_registrations;
  cyclone::CollisionPlane m_ground;
  std::array<cyclone::Contact, kMaxContacts> m_contacts;
  cyclone::CollisionData m_data;
  cyclone::ContactResolver m_resolver;
  std::vector<ContactSnapshot> m_snapshots;
  CollisionEventGenerator m_event_generator;
  CollisionEventDispatcher m_dispatcher;
  int m_step_count = 0;
};

}  // namespace siege_lab

#endif  // SIEGE_LAB_PHYSICS_WORLD_H_
