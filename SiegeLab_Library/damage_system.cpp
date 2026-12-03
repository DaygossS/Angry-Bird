#include "pch.h"
#include "damage_system.h"

#include <algorithm>

#include "scene_objects.h"

namespace siege_lab
{

DamageSystem::DamageSystem(SceneObjects* _scene) : m_scene(_scene)
{
}

void DamageSystem::AddCage(EntityId _cage, float _break_speed)
{
  m_cages.push_back({_cage, _break_speed, false});
}

void DamageSystem::OnCollision(const CollisionEvent& _event)
{
  if (_event.phase != CollisionPhase::kEnter)
  {
    return;
  }
  for (Cage& cage : m_cages)
  {
    const bool touches_cage =
        _event.entity_a == cage.id || _event.entity_b == cage.id;
    // Une cage déjà cassée ne se casse pas deux fois
    if (touches_cage && !cage.broken
        && _event.impact_speed >= cage.break_speed)
    {
      cage.broken = true;
      ++m_broken_since_last_take;
      m_scene->RequestRemove(cage.id);
    }
  }
}

int DamageSystem::TakeBrokenCount()
{
  const int count = m_broken_since_last_take;
  m_broken_since_last_take = 0;
  return count;
}

int DamageSystem::GetIntactCageCount() const
{
  return static_cast<int>(std::count_if(
      m_cages.begin(), m_cages.end(),
      [](const Cage& _cage) { return !_cage.broken; }));
}

void DamageSystem::Reset()
{
  m_cages.clear();
  m_broken_since_last_take = 0;
}

}  // namespace siege_lab
