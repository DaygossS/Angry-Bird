#ifndef SIEGE_LAB_COLLISION_EVENT_H_
#define SIEGE_LAB_COLLISION_EVENT_H_

#include "entity_id.h"

namespace siege_lab
{

// =========================================================================
// Événements de collision (énoncé 00, diagramme « PhysicsWorld and event
// boundaries »). Ils sont PUBLIÉS par la partie physique (PhysicsWorld,
// CollisionEventDispatcher) et ÉCOUTÉS par le gameplay (DamageSystem,
// AudioFeedback). Écrits ici tels que l'énoncé les dessine, pour que la
// partie physique puisse s'y brancher directement.
// =========================================================================

// Enter : deux objets COMMENCENT à se toucher (un choc).
// Exit  : ils ne se touchent plus.
// Un objet posé au repos ne génère AUCUN événement : silence (énoncé).
enum class CollisionPhase
{
  kEnter,
  kExit
};

// Une COPIE des infos d'un contact : on ne garde jamais de pointeur vers
// les contacts de Cyclone, qui sont effacés à chaque pas.
struct CollisionEvent
{
  CollisionPhase phase = CollisionPhase::kEnter;
  EntityId entity_a;
  EntityId entity_b;
  float impact_speed = 0.0f;  // vitesse de rapprochement au choc, en m/s
};

// Tout ce qui veut être prévenu des collisions hérite de cette interface
// et s'abonne auprès du CollisionEventDispatcher.
class ICollisionListener
{
 public:
  virtual ~ICollisionListener() = default;
  virtual void OnCollision(const CollisionEvent& _event) = 0;
};

}  // namespace siege_lab

#endif  // SIEGE_LAB_COLLISION_EVENT_H_
