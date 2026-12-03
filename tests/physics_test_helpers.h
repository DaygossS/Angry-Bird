#ifndef SIEGE_LAB_TESTS_PHYSICS_TEST_HELPERS_H_
#define SIEGE_LAB_TESTS_PHYSICS_TEST_HELPERS_H_

#include <cmath>

#include <cyclone/core.h>

#include "ShotSettings.h"
#include "damage_system.h"
#include "game_entity.h"
#include "physics_world.h"
#include "projectile.h"
#include "scene_objects.h"

namespace siege_lab
{
namespace test
{

inline constexpr float kPhysicsDt = 1.0f / 60.0f;

// Un monde complet sans fenêtre : physique, entités, dégâts
struct PhysicsFixture
{
  PhysicsWorld world;
  SceneObjects scene;
  DamageSystem damage{&scene};

  template <typename T>
  T* Spawn(float _x, float _y, float _z)
  {
    const EntityId id = scene.CreateEntity<T>(cyclone::Vector3(_x, _y, _z));
    T* entity = static_cast<T*>(scene.Get(id));
    entity->RegisterPhysics(world);
    return entity;
  }

  void Run(int _steps)
  {
    for (int step = 0; step < _steps; ++step)
    {
      world.Step(kPhysicsDt);
      scene.FlushRemovals(world);
    }
  }
};

// Réglages de tir à partir d'angles en degrés (convention du lanceur)
inline ShotSettings MakeShot(cyclone::Vector3 _origin, float _azimuth,
                             float _elevation, float _speed)
{
  const float a = _azimuth * 3.14159265f / 180.0f;
  const float e = _elevation * 3.14159265f / 180.0f;
  ShotSettings shot;
  shot.origin = _origin;
  shot.direction = cyclone::Vector3(std::cos(e) * std::cos(a), std::sin(e),
                                    std::cos(e) * std::sin(a));
  shot.speed = _speed;
  return shot;
}

}  // namespace test
}  // namespace siege_lab

#endif  // SIEGE_LAB_TESTS_PHYSICS_TEST_HELPERS_H_
