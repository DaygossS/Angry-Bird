// =========================================================================
// INDICES — Tests du pilier et du cube (énoncé GP-T7 : CO01 à CO03, GO04)
// =========================================================================
//
// Réglages communs à tous ces tests (énoncé) : dt = 1/60, gravité
// (0, -9.81, 0), friction 0.5, restitution 0, amortissement 0.98 / 0.85,
// resolver 100 / 100. Pilier 1×3×1 m, 3 kg, centre (0, 1.5, 0) ; cube
// 1×1×1 m, 1.5 kg, centre (0, 3.5, 0).
//
// 💡 Ces réglages se répètent dans les 3 tests : écris une petite fonction
// d'aide dans le namespace anonyme du fichier (comme RunFrames dans
// orbit_camera_test.cpp) qui fait UN pas physique complet.
//
// GO04 · TEST(Entities, PillarCubeAndCageProfiles)
//   Pilier : masse 3, halfSize (0.5, 1.5, 0.5) ; cube : masse 1.5,
//   halfSize (0.5, 0.5, 0.5). (La cage viendra en M8.)
//
// CO01 · TEST(Tower, RemainsStandingAtRest)
//   780 pas sans projectile. Attendu : le cube reste au-dessus du pilier,
//   aucun ne bouge de plus de 0.15 m à l'horizontale, le pilier penche de
//   moins de 5°, et chaque centre bouge de moins de 0.10 m en hauteur.
//
// CO02 · TEST(Tower, BoxesCollideWithEachOther)
//   Le cube part de (0, 4.5, 0) avec une vitesse (0, -2, 0), 120 pas.
//   Attendu : au moins 1 contact pilier / cube, et le cube reste au moins
//   1.8 m au-dessus du centre du pilier.
//
// CO03 · TEST(Tower, OffCenterHitProducesRotation)
//   Projectile rayon 0.28, 1 kg, départ (-8, 1.1, 0), vitesse
//   (16, 1.5, 0), jusqu'à 600 pas.
//   Attendu : au moins un contact sphère / pilier, le pilier penche d'au
//   moins 15°, et le cube tombe (centre y ≤ 1.0).
// =========================================================================
