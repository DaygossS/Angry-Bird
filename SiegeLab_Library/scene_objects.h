#ifndef SIEGE_LAB_SCENE_OBJECTS_H_
#define SIEGE_LAB_SCENE_OBJECTS_H_

#include <concepts>
#include <vector>

#include <cyclone/core.h>

#include "entity_id.h"
#include "game_entity.h"
#include "object_pool.h"

namespace siege_lab
{

class PhysicsWorld;

inline constexpr int kMaxEntities = 64;

// Le PROPRIÉTAIRE de toutes les entités du jeu (pool générique).
// Pas de unique_ptr (consigne) : le pool range des GameEntity*, créés avec
// new et détruits avec delete grâce au destructeur virtuel.
class SceneObjects
{
 public:
  SceneObjects() = default;
  ~SceneObjects();
  SceneObjects(const SceneObjects&) = delete;
  SceneObjects& operator=(const SceneObjects&) = delete;

  // N'accepte que des classes filles de GameEntity (test GO06)
  template <typename T>
    requires std::derived_from<T, GameEntity>
  EntityId CreateEntity(const cyclone::Vector3& _position)
  {
    const EntityId id = m_pool.Create();
    GameEntity** slot = m_pool.Get(id);
    if (slot == nullptr)
    {
      return EntityId{};
    }
    T* entity = new T();
    entity->SetId(id);
    entity->ConfigurePhysics(_position);
    *slot = entity;
    return id;
  }

  GameEntity* Get(EntityId _id) const;
  // La destruction est DIFFÉRÉE : jamais pendant un pas de physique
  void RequestRemove(EntityId _id);
  const std::vector<EntityId>& GetPendingRemovals() const;
  // Désenregistre de la physique PUIS détruit
  void FlushRemovals(PhysicsWorld& _world);
  void Clear(PhysicsWorld& _world);
  int GetCount() const;

  template <typename Function>
  void ForEach(Function _function) const
  {
    m_pool.ForEach([&_function](GameEntity* _entity) {
      _function(*_entity);
    });
  }

 private:
  void DestroyEntity(EntityId _id, PhysicsWorld& _world);

  ObjectPool<GameEntity*, kMaxEntities> m_pool;
  std::vector<EntityId> m_pending_removals;
};

}  // namespace siege_lab

#endif  // SIEGE_LAB_SCENE_OBJECTS_H_
