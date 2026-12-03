#ifndef SIEGE_LAB_GAME_ENTITY_H_
#define SIEGE_LAB_GAME_ENTITY_H_

#include <cyclone/body.h>
#include <cyclone/core.h>

#include "raylib.h"

#include "entity_id.h"
#include "ghost_trajectory.h"

namespace siege_lab
{

class PhysicsWorld;

inline ::Vector3 ToRaylib(const cyclone::Vector3& _vector)
{
  return {static_cast<float>(_vector.x), static_cast<float>(_vector.y),
          static_cast<float>(_vector.z)};
}

inline cyclone::Vector3 ToCyclone(const ::Vector3& _vector)
{
  return cyclone::Vector3(_vector.x, _vector.y, _vector.z);
}

inline constexpr float kGravity = -9.81f;

class GameEntity
{
 public:
  GameEntity() = default;
  virtual ~GameEntity() = default;
  GameEntity(const GameEntity&) = delete;
  GameEntity& operator=(const GameEntity&) = delete;

  virtual void ConfigurePhysics(const cyclone::Vector3& _position) = 0;
  virtual void RegisterPhysics(PhysicsWorld& _world) = 0;
  virtual void Draw() const = 0;
  virtual bool IsExplosive() const;
  // Les blocs se décrivent comme obstacle pour la trajectoire fantôme
  virtual bool GetGhostObstacle(GhostObstacle& _obstacle) const;

  void SetId(EntityId _id);
  EntityId GetId() const;
  cyclone::RigidBody& GetBody();
  const cyclone::RigidBody& GetBody() const;

 protected:
  // Une masse <= 0 donne un corps fixe (masse infinie)
  void SetupBody(const cyclone::Vector3& _position, float _mass,
                 const cyclone::Matrix3& _inertia);

  cyclone::RigidBody m_body;
  EntityId m_id;
};

}  // namespace siege_lab

#endif  // SIEGE_LAB_GAME_ENTITY_H_
