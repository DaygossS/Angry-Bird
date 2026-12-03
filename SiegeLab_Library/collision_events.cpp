#include "pch.h"
#include "collision_events.h"

#include <algorithm>

namespace siege_lab
{

std::vector<CollisionEvent> CollisionEventGenerator::Generate(
    const std::vector<ContactSnapshot>& _snapshots)
{
  // Paires qui se touchent à ce pas, avec la plus forte vitesse de choc
  std::map<std::uint64_t, PairState> current;
  for (const ContactSnapshot& contact : _snapshots)
  {
    PairState& pair = current[MakePairKey(contact.entity_a,
                                          contact.entity_b)];
    pair.entity_a = contact.entity_a;
    pair.entity_b = contact.entity_b;
    pair.impact_speed = std::max(pair.impact_speed, contact.closing_speed);
  }
  std::vector<CollisionEvent> events;
  for (auto& [key, pair] : current)
  {
    const auto previous = m_touching.find(key);
    if (previous != m_touching.end())
    {
      pair.announced = previous->second.announced;
    }
    else if (pair.impact_speed >= kMinImpactSpeed)
    {
      // Un contact au repos (frôlement) reste silencieux
      pair.announced = true;
      events.push_back({CollisionPhase::kEnter, pair.entity_a,
                        pair.entity_b, pair.impact_speed});
    }
  }
  for (const auto& [key, pair] : m_touching)
  {
    if (current.count(key) == 0 && pair.announced)
    {
      events.push_back({CollisionPhase::kExit, pair.entity_a,
                        pair.entity_b, 0.0f});
    }
  }
  m_touching = current;
  return events;
}

void CollisionEventGenerator::Reset()
{
  m_touching.clear();
}

int CollisionEventGenerator::GetTouchingPairCount() const
{
  return static_cast<int>(m_touching.size());
}

std::uint64_t CollisionEventGenerator::MakePairKey(EntityId _a, EntityId _b)
{
  // Même clé pour (a, b) et (b, a)
  const std::uint64_t key_a =
      (static_cast<std::uint64_t>(_a.slot + 8) << 16)
      | static_cast<std::uint64_t>(_a.generation & 0xFFFF);
  const std::uint64_t key_b =
      (static_cast<std::uint64_t>(_b.slot + 8) << 16)
      | static_cast<std::uint64_t>(_b.generation & 0xFFFF);
  return (std::min(key_a, key_b) << 32) | std::max(key_a, key_b);
}

int CollisionEventDispatcher::Subscribe(ICollisionListener* _listener)
{
  m_subscriptions.push_back({m_next_token, _listener});
  return m_next_token++;
}

void CollisionEventDispatcher::Unsubscribe(int _token)
{
  m_subscriptions.erase(
      std::remove_if(m_subscriptions.begin(), m_subscriptions.end(),
                     [_token](const Subscription& _subscription) {
                       return _subscription.token == _token;
                     }),
      m_subscriptions.end());
}

void CollisionEventDispatcher::UnsubscribeAll()
{
  m_subscriptions.clear();
}

void CollisionEventDispatcher::Publish(
    const std::vector<CollisionEvent>& _events)
{
  // Copie : un listener peut se désabonner pendant la publication
  const std::vector<Subscription> subscriptions = m_subscriptions;
  for (const CollisionEvent& event : _events)
  {
    for (const Subscription& subscription : subscriptions)
    {
      subscription.listener->OnCollision(event);
    }
  }
}

int CollisionEventDispatcher::GetListenerCount() const
{
  return static_cast<int>(m_subscriptions.size());
}

}  // namespace siege_lab
