#ifndef SIEGE_LAB_BLOCK_H_
#define SIEGE_LAB_BLOCK_H_

#include <cyclone/collide_fine.h>

#include "raylib.h"

#include "game_entity.h"

namespace siege_lab
{

inline constexpr float kCageBreakSpeed = 3.0f;

class Block : public GameEntity
{
 public:
  void RegisterPhysics(PhysicsWorld& _world) override;
  void Draw() const override;
  bool GetGhostObstacle(GhostObstacle& _obstacle) const override;

  cyclone::Vector3 GetHalfSize() const;
  float GetMass() const;

 protected:
  // Une masse <= 0 donne un bloc fixe
  void ConfigureBox(const cyclone::Vector3& _position,
                    const cyclone::Vector3& _half_size, float _mass);
  virtual Color GetColor() const = 0;

  cyclone::CollisionBox m_box;
};

class PillarBlock : public Block
{
 public:
  void ConfigurePhysics(const cyclone::Vector3& _position) override;

 protected:
  Color GetColor() const override;
};

class CubeBlock : public Block
{
 public:
  void ConfigurePhysics(const cyclone::Vector3& _position) override;

 protected:
  Color GetColor() const override;
};

class CageBlock : public Block
{
 public:
  void ConfigurePhysics(const cyclone::Vector3& _position) override;
  void Draw() const override;

 protected:
  Color GetColor() const override;
};

}  // namespace siege_lab

#endif  // SIEGE_LAB_BLOCK_H_
