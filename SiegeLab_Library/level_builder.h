#ifndef SIEGE_LAB_LEVEL_BUILDER_H_
#define SIEGE_LAB_LEVEL_BUILDER_H_

#include <vector>

#include "entity_id.h"

namespace siege_lab
{

class DamageSystem;
class PhysicsWorld;
class SceneObjects;

struct LevelEntities
{
  EntityId pillar;
  EntityId cube;
  EntityId cage;
  std::vector<EntityId> extras;
};

// Construit un niveau à partir de données, sans toucher au rendu
class LevelBuilder
{
 public:
  // La scène de référence de l'énoncé : pilier, cube posé dessus, cage
  static LevelEntities BuildReference(SceneObjects& _scene,
                                      PhysicsWorld& _world,
                                      DamageSystem& _damage);
  // La référence + d'autres tours pour les réactions en chaîne
  static LevelEntities BuildSiegeLevel(SceneObjects& _scene,
                                       PhysicsWorld& _world,
                                       DamageSystem& _damage);
};

}  // namespace siege_lab

#endif  // SIEGE_LAB_LEVEL_BUILDER_H_
