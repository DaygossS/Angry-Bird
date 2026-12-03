#include "pch.h"
#include "explosion_system.h"

#include "game_entity.h"
#include "scene_objects.h"

namespace siege_lab
{

namespace
{
cyclone::Explosion* MakeGameplayExplosion(const cyclone::Vector3& _position)
{
  cyclone::Explosion* explosion = new cyclone::Explosion();
  explosion->detonation = _position;
  explosion->implosionMinRadius = 0.2f;
  explosion->implosionMaxRadius = 4.0f;
  explosion->implosionDuration = 0.1f;
  explosion->implosionForce = 20.0f;
  explosion->shockwaveSpeed = 15.0f;
  explosion->shockwaveThickness = 1.0f;
  explosion->peakConcussionForce = 400.0f;
  explosion->concussionDuration = 0.5f;
  explosion->peakConvectionForce = 40.0f;
  explosion->chimneyRadius = 2.0f;
  explosion->chimneyHeight = 4.0f;
  explosion->convectionDuration = 1.0f;
  explosion->resetTime();
  return explosion;
}
}  // namespace

ExplosionSystem::ExplosionSystem(SceneObjects* _scene) : m_scene(_scene)
{
}

ExplosionSystem::~ExplosionSystem()
{
  Clear();
}

void ExplosionSystem::Arm(EntityId _projectile)
{
  m_armed = _projectile;
}

void ExplosionSystem::OnCollision(const CollisionEvent& _event)
{
  const bool involves_armed =
      _event.entity_a == m_armed || _event.entity_b == m_armed;
  if (_event.phase != CollisionPhase::kEnter || !involves_armed
      || _event.impact_speed < kDetonationSpeed)
  {
    return;
  }
  // Une seule explosion par projectile : on le désarme tout de suite
  GameEntity* projectile = m_scene->Get(m_armed);
  if (projectile != nullptr)
  {
    m_pending = true;
    m_pending_position = projectile->GetBody().getPosition();
    m_scene->RequestRemove(m_armed);
  }
  m_armed = EntityId{};
}

void ExplosionSystem::ApplyForces(float _dt)
{
  m_registry.updateForces(_dt);
}

void ExplosionSystem::Update(float _dt)
{
  if (m_pending)
  {
    m_pending = false;
    Detonate(m_pending_position);
  }
  // Une horloge par explosion, avancée une fois par pas
  for (cyclone::Explosion* explosion : m_explosions)
  {
    explosion->advanceTime(_dt);
  }
  for (auto it = m_explosions.begin(); it != m_explosions.end();)
  {
    if ((*it)->hasExpired())
    {
      m_registry.removeGenerator(*it);
      delete *it;
      it = m_explosions.erase(it);
    }
    else
    {
      ++it;
    }
  }
}

void ExplosionSystem::ForgetBody(cyclone::RigidBody* _body)
{
  m_registry.removeBody(_body);
}

void ExplosionSystem::Clear()
{
  m_registry.clear();
  for (cyclone::Explosion* explosion : m_explosions)
  {
    delete explosion;
  }
  m_explosions.clear();
  m_armed = EntityId{};
  m_pending = false;
}

int ExplosionSystem::GetDetonationCount() const
{
  return m_detonation_count;
}

int ExplosionSystem::GetActiveCount() const
{
  return static_cast<int>(m_explosions.size());
}

bool ExplosionSystem::HasPendingDetonation() const
{
  return m_pending;
}

void ExplosionSystem::Detonate(const cyclone::Vector3& _position)
{
  cyclone::Explosion* explosion = MakeGameplayExplosion(_position);
  m_explosions.push_back(explosion);
  ++m_detonation_count;
  // Seuls les corps dynamiques vivants sont soufflés (pas la cage)
  m_scene->ForEach([this, explosion](GameEntity& _entity) {
    if (_entity.GetBody().getInverseMass() > 0.0f)
    {
      m_registry.add(&_entity.GetBody(), explosion);
    }
  });
}

}  // namespace siege_lab
