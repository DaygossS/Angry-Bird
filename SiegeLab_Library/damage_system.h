#ifndef SIEGE_LAB_DAMAGE_SYSTEM_H_
#define SIEGE_LAB_DAMAGE_SYSTEM_H_

#include <vector>

#include "collision_event.h"
#include "entity_id.h"

namespace siege_lab
{

class SceneObjects;

// Casse les cages sur un CHOC (Enter) assez fort, quel que soit l'objet
// qui les touche : projectile ou cube (énoncé M8, M9).
class DamageSystem : public ICollisionListener
{
 public:
  explicit DamageSystem(SceneObjects* _scene);

  void AddCage(EntityId _cage, float _break_speed);
  void OnCollision(const CollisionEvent& _event) override;
  // Nombre de cages cassées depuis le dernier appel (puis remis à 0)
  int TakeBrokenCount();
  int GetIntactCageCount() const;
  void Reset();

 private:
  struct Cage
  {
    EntityId id;
    float break_speed;
    bool broken;
  };

  SceneObjects* m_scene;
  std::vector<Cage> m_cages;
  int m_broken_since_last_take = 0;
};

}  // namespace siege_lab

#endif  // SIEGE_LAB_DAMAGE_SYSTEM_H_
