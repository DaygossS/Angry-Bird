#include "pch.h"
#include "game_entity.h"

namespace siege_lab
{

bool GameEntity::IsExplosive() const
{
  return false;
}

bool GameEntity::GetGhostObstacle(GhostObstacle& _obstacle) const
{
  return false;
}

void GameEntity::SetId(EntityId _id)
{
  m_id = _id;
}

EntityId GameEntity::GetId() const
{
  return m_id;
}

cyclone::RigidBody& GameEntity::GetBody()
{
  return m_body;
}

const cyclone::RigidBody& GameEntity::GetBody() const
{
  return m_body;
}

void GameEntity::SetupBody(const cyclone::Vector3& _position, float _mass,
                           const cyclone::Matrix3& _inertia)
{
  const bool is_dynamic = _mass > 0.0f;
  if (is_dynamic)
  {
    m_body.setMass(_mass);
  }
  else
  {
    m_body.setInverseMass(0.0f);
  }
  m_body.setInertiaTensor(_inertia);
  m_body.setDamping(0.98f, 0.85f);
  m_body.setAcceleration(is_dynamic ? cyclone::Vector3(0.0f, kGravity, 0.0f)
                                    : cyclone::Vector3());
  m_body.setPosition(_position);
  m_body.setOrientation(1.0f, 0.0f, 0.0f, 0.0f);
  m_body.setVelocity(cyclone::Vector3());
  m_body.setRotation(cyclone::Vector3());
  m_body.setCanSleep(is_dynamic);
  m_body.setAwake(is_dynamic);
  m_body.calculateDerivedData();
  m_body.clearAccumulators();
}

}  // namespace siege_lab
