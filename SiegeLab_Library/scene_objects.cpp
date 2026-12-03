#include "pch.h"
#include "scene_objects.h"

#include <algorithm>

#include "physics_world.h"

namespace siege_lab
{

SceneObjects::~SceneObjects()
{
  m_pool.ForEach([](GameEntity*& _entity) {
    delete _entity;
    _entity = nullptr;
  });
}

GameEntity* SceneObjects::Get(EntityId _id) const
{
  GameEntity* const* slot = m_pool.Get(_id);
  return slot != nullptr ? *slot : nullptr;
}

void SceneObjects::RequestRemove(EntityId _id)
{
  const bool already_queued =
      std::find(m_pending_removals.begin(), m_pending_removals.end(), _id)
      != m_pending_removals.end();
  if (!already_queued && Get(_id) != nullptr)
  {
    m_pending_removals.push_back(_id);
  }
}

const std::vector<EntityId>& SceneObjects::GetPendingRemovals() const
{
  return m_pending_removals;
}

void SceneObjects::FlushRemovals(PhysicsWorld& _world)
{
  for (const EntityId id : m_pending_removals)
  {
    DestroyEntity(id, _world);
  }
  m_pending_removals.clear();
}

void SceneObjects::Clear(PhysicsWorld& _world)
{
  std::vector<EntityId> ids;
  m_pool.ForEach([&ids](GameEntity* _entity) {
    ids.push_back(_entity->GetId());
  });
  for (const EntityId id : ids)
  {
    DestroyEntity(id, _world);
  }
  m_pending_removals.clear();
  m_pool.Clear();
}

int SceneObjects::GetCount() const
{
  return m_pool.GetLiveCount();
}

void SceneObjects::DestroyEntity(EntityId _id, PhysicsWorld& _world)
{
  GameEntity** slot = m_pool.Get(_id);
  if (slot == nullptr)
  {
    return;
  }
  // D'abord retirer de la physique, ensuite seulement détruire
  _world.UnregisterObject(_id);
  delete *slot;
  *slot = nullptr;
  m_pool.Destroy(_id);
}

}  // namespace siege_lab
