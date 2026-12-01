#ifndef SIEGE_LAB_PROJECTILE_H_
#define SIEGE_LAB_PROJECTILE_H_

// =========================================================================
// INDICES — Projectile (énoncé M3, tests GO03, PR01 à PR05)
// =========================================================================
//
// RÔLE : classe ABSTRAITE commune aux deux projectiles. Elle hérite de
// GameEntity et COMPOSE (= a un membre) une sphère de collision.
// Ce qui est pareil pour les deux projectiles est ici (tir, dessin) ;
// seuls la masse et le rayon changent dans les classes filles.
//
// CE QU'IL FAUT DÉCLARER :
//   - Hérite en public de GameEntity.
//   - Membre : cyclone::CollisionSphere m_sphere;  (include
//     <cyclone/collide_fine.h>)
//   - Fire(position de départ, vitesse initiale) : place le corps et lui
//     donne sa vitesse. Plus tard, Fire recevra un ShotSettings (fait par
//     ton binôme sur la branche S1).
//   - Draw() const override : dessine une sphère raylib à la position du
//     corps.
//   - Getters pour les tests : GetRadius(), GetMass()...
//
// LE LIEN CORPS <-> SPHÈRE (très important) :
//   m_sphere.body doit POINTER vers m_body (le corps de GameEntity).
//   m_sphere.radius = le rayon.
//   Fais-le dans le constructeur (ou ConfigurePhysics), une seule fois.
//
// FONCTIONS CYCLONE À REGARDER (cyclone/include/cyclone/body.h) :
//   setPosition, setVelocity, setAcceleration (la gravité !),
//   setDamping, setMass, setInertiaTensor, setAwake, setCanSleep,
//   calculateDerivedData, integrate, getPosition, getVelocity.
//
// CONVERSION Cyclone -> raylib : DrawSphere veut un ::Vector3 (raylib),
//   le corps donne un cyclone::Vector3 -> écris une petite fonction de
//   conversion (dans game_entity.h par exemple) plutôt que de répéter
//   les static_cast partout (tu en as 3 dans le main en ce moment).
// =========================================================================

#endif  // SIEGE_LAB_PROJECTILE_H_
