#include "pch.h"

// =========================================================================
// INDICES — projectile.cpp
// =========================================================================
//
// Pense à #include "projectile.h" et "raymath.h" si besoin.
//
// Fire(position, vitesse) :
//   1. placer le corps (setPosition) ;
//   2. lui donner sa vitesse (setVelocity) ;
//   3. le réveiller (setAwake) — un corps endormi ne bouge pas ;
//   4. calculateDerivedData() : OBLIGATOIRE après avoir changé position
//      ou orientation à la main, sinon Cyclone garde les anciennes
//      valeurs dans ses calculs.
//   Test PR02 : départ (-8, 1, 0), azimut 0°, élévation 30°, 20 m/s
//   -> vitesse ≈ (17.3205, 10, 0). C'est la direction du lanceur × vitesse
//   (même calcul que FreeCamera::GetForward, multiplié par 20).
//
// Draw() const :
//   DrawSphere(position convertie en ::Vector3, rayon, couleur).
//   Énoncé : on dessine TOUJOURS à partir de la position du corps Cyclone,
//   jamais d'une position « inventée ».
//
// LA BOUCLE PHYSIQUE TEMPORAIRE (énoncé M3, étape 3 — remplacée en M6 par
// PhysicsWorld) : à chaque pas de 1/60 s, dans cet ordre :
//   1. body.integrate(dt)            : Cyclone fait avancer le corps ;
//   2. sphere.calculateInternals()   : la sphère suit le corps ;
//   3. CollisionData data; data.reset(...) : vide la liste de contacts
//      (regarde struct CollisionData dans collide_fine.h : il lui faut un
//      tableau de cyclone::Contact, friction, restitution, tolerance) ;
//   4. CollisionDetector::sphereAndHalfSpace(sphere, sol, &data) :
//      cherche les contacts sphère / sol (le sol = cyclone::CollisionPlane
//      avec direction (0,1,0) et offset 0) ;
//   5. ContactResolver resolver(...); resolver.resolveContacts(
//        data.contactArray, data.contactCount, dt) : corrige les positions
//      et vitesses pour que la sphère ne traverse pas le sol (test PR04).
//
// ⚠️ PR05 : la physique avance toujours par pas FIXES de 1/60 s, peu
//   importe les FPS d'affichage. Dans le main, cherche « accumulateur de
//   temps » : on ajoute GetFrameTime() à un compteur, et tant qu'il
//   dépasse 1/60, on fait un pas et on retire 1/60.
// =========================================================================
