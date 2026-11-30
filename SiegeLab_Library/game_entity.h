#ifndef SIEGE_LAB_GAME_ENTITY_H_
#define SIEGE_LAB_GAME_ENTITY_H_

// =========================================================================
// INDICES — GameEntity (énoncé M3, tests GO01, GO02)
// =========================================================================
//
// ORDRE CONSEILLÉ POUR M3 + M5 (un fichier = une étape) :
//   1. game_entity.h       : la classe mère abstraite (ici)
//   2. projectile.h        : une sphère qui vole
//   3. standard_projectile.h / heavy_projectile.h : les deux profils
//   4. tests/projectile_test.cpp : PR02, PR03, PR04 (TDD : avant le code !)
//   5. block.h, pillar_block.h, cube_block.h : les boîtes (M5)
//   6. tests/tower_test.cpp : CO01, CO02, CO03
//   7. scene_objects.h     : qui POSSÈDE tout ça (avec ton ObjectPool)
//
// RÔLE : tout ce qui existe physiquement dans le jeu (projectile, bloc)
// hérite de GameEntity. Elle POSSÈDE un corps Cyclone (cyclone::RigidBody).
//
// CE QU'IL FAUT DÉCLARER :
//   - Includes : <cyclone/body.h> (et raylib si besoin).
//   - Une classe abstraite : au moins une fonction virtuelle pure (= 0).
//     Comme ICameraController : pense au destructeur virtuel !
//   - Membre protégé (protected, pour que les filles y accèdent) :
//       cyclone::RigidBody m_body;
//   - Fonctions virtuelles pures (le diagramme de l'énoncé) :
//       ConfigurePhysics()  : règle masse, inertie, amortissement...
//       Draw() const        : se dessine avec raylib
//   - Getters utiles pour les tests : GetBody() (référence const) ;
//     plus tard un EntityId (entity_id.h) quand SceneObjects existera.
//
// ⚠️ PIÈGE : un RigidBody ne doit JAMAIS changer d'adresse en mémoire
// (les colliders et Cyclone gardent des pointeurs dessus). Interdis la
// copie de GameEntity comme dans ObjectPool (= delete).
//
// ⚠️ PIÈGE NOMS : raylib et Cyclone ont TOUS LES DEUX un type Vector3.
// Écris toujours cyclone::Vector3 ou ::Vector3 (raylib) pour ne pas les
// confondre. Énoncé : dans ce Cyclone, les constantes Vector3::X / Y sont
// inversées -> écris tes vecteurs à la main, ex. cyclone::Vector3(0, 1, 0).
//
// TEST GO02 : dans un test, crée une petite classe fille qui compte ses
// appels à Draw() — même idée que SpyCameraController dans
// tests/camera_manager_test.cpp.
// =========================================================================

#endif  // SIEGE_LAB_GAME_ENTITY_H_
