#ifndef SIEGE_LAB_CUBE_BLOCK_H_
#define SIEGE_LAB_CUBE_BLOCK_H_

// =========================================================================
// INDICES — CubeBlock (énoncé M5, tests CO01 à CO03, GO04)
// =========================================================================
//
// RÔLE : le cube posé SUR le pilier. Comme PillarBlock, autres valeurs :
//   - taille 1 × 1 × 1 m -> halfSize (0.5, 0.5, 0.5)
//   - masse 1.5 kg
//   - centre (0, 3.5, 0)
//
// Question à te poser : pourquoi 3.5 ? Le pilier va de y = 0 à y = 3
// (centre 1.5 ± 1.5). Le cube fait 1 m de haut, donc son centre est à
// 3 + 0.5. Ils se TOUCHENT à y = 3 sans se chevaucher (énoncé).
//
// Pour la boucle physique, il faudra maintenant tester aussi :
//   CollisionDetector::boxAndHalfSpace (boîte / sol),
//   CollisionDetector::boxAndBox (pilier / cube),
//   CollisionDetector::boxAndSphere (bloc / projectile).
// Et le resolver avec 100 itérations (énoncé : solver 100/100).
// =========================================================================

#endif  // SIEGE_LAB_CUBE_BLOCK_H_
