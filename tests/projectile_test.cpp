// =========================================================================
// INDICES — Tests des projectiles (énoncé GP-T5 : PR01 à PR05, et GO03)
// =========================================================================
//
// Modèle : tests/free_camera_test.cpp (même structure Prepare / Run /
// Check, même namespace, ExpectVector3Near de test_helpers.h).
// ⚠️ ExpectVector3Near prend des ::Vector3 raylib : convertis d'abord tes
// cyclone::Vector3, ou compare x, y, z un par un avec EXPECT_NEAR.
//
// ORDRE CONSEILLÉ (du plus simple au plus dur) :
//
// GO03 · TEST(Entities, ProjectileProfilesAreDistinct)
//   Standard : masse 1, rayon 0.28 ; lourd : masse 2, rayon 0.36.
//
// PR02 · TEST(Projectile, InitialVelocityMatchesAim)
//   Départ (-8, 1, 0), azimut 0°, élévation 30°, 20 m/s.
//   Attendu : vitesse ≈ (17.3205, 10.0, 0.0), tolérance 1e-3.
//
// PR03 · TEST(Projectile, FallsUnderGravity)
//   Sans sol. Départ (0, 20, 0), vitesse nulle, amortissement 1
//   (= aucun freinage), corps qui ne s'endort pas (setCanSleep(false)).
//   60 pas de integrate(1/60).
//   Attendu : vitesse y ≈ -9.81 (± 0.05), position y ≈ 15.01 (± 0.10).
//
// PR04 · TEST(Projectile, DoesNotCrossGround)
//   Rayon 0.5, départ (0, 3, 0), sol y = 0, 180 pas avec la boucle
//   complète (integrate + détection + resolver, voir projectile.cpp).
//   Attendu : au moins 1 contact, et y final ≈ 0.5 (± 0.1).
//
// PR05 · TEST(Projectile, IsIndependentOfRenderFPS)
//   Quand ton accumulateur de pas fixes existera : 120 pas de 1/60 dans
//   les deux cas -> même position et même vitesse (± 1e-4).
//
// PR01 (un seul tir par appui) dépend du lanceur et des entrées : à faire
// avec ton binôme quand sa branche S1 sera fusionnée.
// =========================================================================
