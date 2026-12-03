#ifndef SIEGE_LAB_COLLISION_EVENT_H_
#define SIEGE_LAB_COLLISION_EVENT_H_

#include "entity_id.h"

namespace siege_lab
{
enum class CollisionPhase
{
  kEnter,
  kExit
};

struct CollisionEvent
{
  CollisionPhase phase = CollisionPhase::kEnter;
  EntityId entity_a;
  EntityId entity_b;
  float impact_speed = 0.0f;
};

class ICollisionListener
{
 public:
  virtual ~ICollisionListener() = default;
  virtual void OnCollision(const CollisionEvent& _event) = 0;
};

}  // namespace siege_lab

#endif  // SIEGE_LAB_COLLISION_EVENT_H_
