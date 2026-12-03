#include "pch.h"
#include "projectile.h"

#include "physics_world.h"

namespace siege_lab
{

namespace
{
constexpr float kStandardMass = 1.0f;
constexpr float kStandardRadius = 0.28f;
constexpr float kHeavyMass = 2.0f;
constexpr float kHeavyRadius = 0.36f;
constexpr float kExplosiveMass = 1.5f;
constexpr float kExplosiveRadius = 0.32f;
}  // namespace

void Projectile::RegisterPhysics(PhysicsWorld& _world)
{
  _world.RegisterSphere(m_id, &m_body, &m_sphere);
}

void Projectile::Draw() const
{
  DrawSphere(ToRaylib(m_body.getPosition()), GetRadius(), GetColor());
}

void Projectile::Fire(const ShotSettings& _settings)
{
  m_body.setPosition(_settings.origin);
  m_body.setVelocity(_settings.direction * _settings.speed);
  m_body.setRotation(cyclone::Vector3());
  m_body.setAwake(true);
  m_body.calculateDerivedData();
  m_sphere.calculateInternals();
}

float Projectile::GetRadius() const
{
  return static_cast<float>(m_sphere.radius);
}

float Projectile::GetMass() const
{
  return static_cast<float>(m_body.getMass());
}

void Projectile::ConfigureSphere(const cyclone::Vector3& _position,
                                 float _mass, float _radius)
{
  // Inertie d'une sphère pleine : 2/5 m r²
  const float inertia = 0.4f * _mass * _radius * _radius;
  cyclone::Matrix3 tensor;
  tensor.setInertiaTensorCoeffs(inertia, inertia, inertia);
  SetupBody(_position, _mass, tensor);
  m_sphere.body = &m_body;
  m_sphere.radius = _radius;
  m_sphere.calculateInternals();
}

void StandardProjectile::ConfigurePhysics(const cyclone::Vector3& _position)
{
  ConfigureSphere(_position, kStandardMass, kStandardRadius);
}

Color StandardProjectile::GetColor() const
{
  return MAROON;
}

void HeavyProjectile::ConfigurePhysics(const cyclone::Vector3& _position)
{
  ConfigureSphere(_position, kHeavyMass, kHeavyRadius);
}

Color HeavyProjectile::GetColor() const
{
  return DARKGRAY;
}

void ExplosiveProjectile::ConfigurePhysics(const cyclone::Vector3& _position)
{
  ConfigureSphere(_position, kExplosiveMass, kExplosiveRadius);
}

bool ExplosiveProjectile::IsExplosive() const
{
  return true;
}

Color ExplosiveProjectile::GetColor() const
{
  return ORANGE;
}

}  // namespace siege_lab
