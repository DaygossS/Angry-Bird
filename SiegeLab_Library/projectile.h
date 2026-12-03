#ifndef SIEGE_LAB_PROJECTILE_H_
#define SIEGE_LAB_PROJECTILE_H_

#include <cyclone/collide_fine.h>

#include "raylib.h"

#include "ShotSettings.h"
#include "game_entity.h"

namespace siege_lab
{

class Projectile : public GameEntity
{
 public:
  void RegisterPhysics(PhysicsWorld& _world) override;
  void Draw() const override;

  void Fire(const ShotSettings& _settings);
  float GetRadius() const;
  float GetMass() const;

 protected:
  void ConfigureSphere(const cyclone::Vector3& _position, float _mass,
                       float _radius);
  virtual Color GetColor() const = 0;

  cyclone::CollisionSphere m_sphere;
};

class StandardProjectile : public Projectile
{
 public:
  void ConfigurePhysics(const cyclone::Vector3& _position) override;

 protected:
  Color GetColor() const override;
};

class HeavyProjectile : public Projectile
{
 public:
  void ConfigurePhysics(const cyclone::Vector3& _position) override;

 protected:
  Color GetColor() const override;
};

class ExplosiveProjectile : public Projectile
{
 public:
  void ConfigurePhysics(const cyclone::Vector3& _position) override;
  bool IsExplosive() const override;

 protected:
  Color GetColor() const override;
};

}  // namespace siege_lab

#endif  // SIEGE_LAB_PROJECTILE_H_
