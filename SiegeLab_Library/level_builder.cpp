#include "pch.h"
#include "level_builder.h"

#include <cyclone/core.h>

#include "block.h"
#include "damage_system.h"
#include "physics_world.h"
#include "scene_objects.h"

namespace siege_lab
{

namespace
{
enum class BlockKind
{
  kPillar,
  kCube
};

struct BlockPlacement
{
  BlockKind kind;
  float x;
  float y;
  float z;
};

// Tours supplémentaires : une rangée de dominos et une tour derrière la cage
constexpr BlockPlacement kExtraBlocks[] = {
    {BlockKind::kPillar, -1.8f, 1.5f, -2.5f},
    {BlockKind::kPillar, -0.4f, 1.5f, -2.5f},
    {BlockKind::kPillar, 1.0f, 1.5f, -2.5f},
    {BlockKind::kPillar, 2.4f, 1.5f, -2.5f},
    {BlockKind::kCube, 2.4f, 3.5f, -2.5f},
    {BlockKind::kPillar, 6.0f, 1.5f, 0.0f},
    {BlockKind::kCube, 6.0f, 3.5f, 0.0f},
    {BlockKind::kCube, 1.5f, 0.5f, 2.5f},
    {BlockKind::kCube, 2.6f, 0.5f, 2.5f},
    {BlockKind::kCube, 2.05f, 1.5f, 2.5f},
};

template <typename T>
EntityId Spawn(SceneObjects& _scene, PhysicsWorld& _world, float _x,
               float _y, float _z)
{
  const EntityId id = _scene.CreateEntity<T>(cyclone::Vector3(_x, _y, _z));
  GameEntity* entity = _scene.Get(id);
  if (entity != nullptr)
  {
    entity->RegisterPhysics(_world);
  }
  return id;
}
}  // namespace

LevelEntities LevelBuilder::BuildReference(SceneObjects& _scene,
                                           PhysicsWorld& _world,
                                           DamageSystem& _damage)
{
  LevelEntities level;
  level.pillar = Spawn<PillarBlock>(_scene, _world, 0.0f, 1.5f, 0.0f);
  level.cube = Spawn<CubeBlock>(_scene, _world, 0.0f, 3.5f, 0.0f);
  level.cage = Spawn<CageBlock>(_scene, _world, 3.6f, 0.65f, 0.0f);
  _damage.AddCage(level.cage, kCageBreakSpeed);
  return level;
}

LevelEntities LevelBuilder::BuildSiegeLevel(SceneObjects& _scene,
                                            PhysicsWorld& _world,
                                            DamageSystem& _damage)
{
  LevelEntities level = BuildReference(_scene, _world, _damage);
  for (const BlockPlacement& block : kExtraBlocks)
  {
    const EntityId id =
        block.kind == BlockKind::kPillar
            ? Spawn<PillarBlock>(_scene, _world, block.x, block.y, block.z)
            : Spawn<CubeBlock>(_scene, _world, block.x, block.y, block.z);
    level.extras.push_back(id);
  }
  return level;
}

}  // namespace siege_lab
