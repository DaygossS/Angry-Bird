#ifndef SIEGE_LAB_PILLAR_BLOCK_H_
#define SIEGE_LAB_PILLAR_BLOCK_H_

// =========================================================================
// INDICES — PillarBlock (énoncé M5, tests CO01 à CO03, GO04)
// =========================================================================
//
// RÔLE : le pilier. Hérite de Block, et ne fait que ConfigurePhysics().
//
// VALEURS DE L'ÉNONCÉ (à mettre en constantes constexpr) :
//   - taille complète 1 × 3 × 1 m  -> halfSize (0.5, 1.5, 0.5)
//   - masse 3 kg
//   - centre (0, 1.5, 0)  : il touche le sol (y = 0) sans s'enfoncer
//   - gravité (0, -9.81, 0)
//   - amortissement linéaire 0.98, angulaire 0.85
//   - (friction 0.5 et restitution 0 vont dans la CollisionData, pas
//     dans le corps)
//
// ⚠️ CO01 : le pilier doit rester DEBOUT 780 pas (13 s) sans projectile.
// S'il glisse ou bascule tout seul, vérifie d'abord l'inertie et que le
// centre est bien à 1.5 (ni dans le sol, ni au-dessus).
// =========================================================================

#endif  // SIEGE_LAB_PILLAR_BLOCK_H_
