#ifndef SIEGE_LAB_COLLISION_EVENTS_H_
#define SIEGE_LAB_COLLISION_EVENTS_H_

#include <cstdint>
#include <map>
#include <vector>

#include <cyclone/core.h>

#include "collision_event.h"
#include "entity_id.h"

namespace siege_lab
{

inline constexpr float kMinImpactSpeed = 0.25f;

// Copie d'un contact Cyclone, prise juste avant la résolution
struct ContactSnapshot
{
  EntityId entity_a;
  EntityId entity_b;
  cyclone::Vector3 point;
  cyclone::Vector3 normal;
  float closing_speed = 0.0f;
};

// Transforme les contacts de chaque pas en épisodes Enter / Exit
class CollisionEventGenerator
{
 public:
  std::vector<CollisionEvent> Generate(
      const std::vector<ContactSnapshot>& _snapshots);
  void Reset();
  int GetTouchingPairCount() const;

 private:
  struct PairState
  {
    EntityId entity_a;
    EntityId entity_b;
    float impact_speed = 0.0f;
    bool announced = false;
  };

  static std::uint64_t MakePairKey(EntityId _a, EntityId _b);

  std::map<std::uint64_t, PairState> m_touching;
};

class CollisionEventDispatcher
{
 public:
  // Renvoie un jeton à garder pour se désabonner
  int Subscribe(ICollisionListener* _listener);
  void Unsubscribe(int _token);
  void UnsubscribeAll();
  void Publish(const std::vector<CollisionEvent>& _events);
  int GetListenerCount() const;

 private:
  struct Subscription
  {
    int token;
    ICollisionListener* listener;
  };

  std::vector<Subscription> m_subscriptions;
  int m_next_token = 1;
};

}  // namespace siege_lab

#endif  // SIEGE_LAB_COLLISION_EVENTS_H_
