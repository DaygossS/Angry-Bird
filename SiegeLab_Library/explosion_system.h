#ifndef SIEGE_LAB_EXPLOSION_SYSTEM_H_
#define SIEGE_LAB_EXPLOSION_SYSTEM_H_

#include <vector>

#include <cyclone/body.h>
#include <cyclone/fgen.h>

#include "collision_event.h"
#include "entity_id.h"

namespace siege_lab
{

class SceneObjects;

inline constexpr float kDetonationSpeed = 2.0f;

// Fait exploser le projectile explosif à son premier vrai choc, puis gère
// la vie des explosions (énoncé 03, étapes H et J)
class ExplosionSystem : public ICollisionListener
{
 public:
  explicit ExplosionSystem(SceneObjects* _scene);
  ~ExplosionSystem() override;
  ExplosionSystem(const ExplosionSystem&) = delete;
  ExplosionSystem& operator=(const ExplosionSystem&) = delete;

  // Le projectile qui explosera à son premier choc
  void Arm(EntityId _projectile);
  void OnCollision(const CollisionEvent& _event) override;

  // À appeler à chaque pas, AVANT la physique
  void ApplyForces(float _dt);
  // À appeler à chaque pas, APRÈS la physique
  void Update(float _dt);
  // À appeler avant de détruire un corps
  void ForgetBody(cyclone::RigidBody* _body);
  void Clear();

  int GetDetonationCount() const;
  int GetActiveCount() const;
  bool HasPendingDetonation() const;

 private:
  void Detonate(const cyclone::Vector3& _position);

  SceneObjects* m_scene;
  cyclone::ForceRegistry m_registry;
  std::vector<cyclone::Explosion*> m_explosions;
  EntityId m_armed;
  bool m_pending = false;
  cyclone::Vector3 m_pending_position;
  int m_detonation_count = 0;
};

}  // namespace siege_lab

#endif  // SIEGE_LAB_EXPLOSION_SYSTEM_H_
