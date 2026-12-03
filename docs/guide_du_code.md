# Siege Lab — Guide du code

Ce guide explique **à quoi sert chaque fichier et chaque fonction
importante**, et comment tout s'enchaîne. Pour les **raisons** des choix
d'architecture, voir `explications.md` ; pour la version courte à rendre,
voir `rapport_technique.md`.

---

## 1. Le parcours d'une frame

```
main
 └─ GameController::Run()                    (boucle jusqu'à la fermeture)
     ├─ ProcessInput()                      lit clavier + souris -> m_input
     ├─ CameraManager::Update()             la caméra active bouge
     ├─ tant qu'il reste >= 1/60 s :
     │    FixedTick(1/60)                   UN pas de jeu
     │      ├─ UpdateLauncher()             visée + trajectoire fantôme
     │      ├─ GameStateMachine::Update()   règles (tir ? victoire ? défaite ?)
     │      ├─ LaunchProjectile()           si un tir a été demandé
     │      ├─ StepPhysics()                forces, physique, cage, suppressions
     │      ├─ UpdateProjectileState()      le tir vole-t-il encore ?
     │      └─ Restart()                    si une nouvelle partie est demandée
     └─ Draw()                              décor, entités, courbe, textes
```

## 2. Le parcours d'un tir

1. Le joueur appuie sur **Espace** → `ReadActions` met
   `m_input.fire_pressed = true` (un appui = une seule fois).
2. `PlayingState::HandleFire` : s'il reste un projectile et qu'aucun ne
   vole, `rounds_left--`, `fire_requested = true`, son de tir.
3. `GameController::LaunchProjectile` crée le bon projectile dans
   `SceneObjects`, l'enregistre dans `PhysicsWorld`, et `Fire()` lui donne
   sa vitesse (direction × puissance du lanceur).
4. À chaque pas, `PhysicsWorld::Step` le fait voler et détecte ses chocs.
5. Un choc avec la cage ≥ 3 m/s → `DamageSystem` casse la cage →
   `OnCageDestroyed` → `PlayingState` déclare la **victoire**.

---

## 3. Les fichiers, module par module

### 3.1 Démarrage et chef d'orchestre

| Fichier | Rôle |
|---|---|
| `src/Game/main.cpp` | Ouvre la fenêtre et la carte son, crée le `GameController`, appelle `Run()`, referme tout dans le bon ordre. |
| `game_controller.h/.cpp` | Possède tout et fait tourner le jeu. |

**Fonctions de `GameController`**

| Fonction | Ce qu'elle fait |
|---|---|
| `Run()` | La boucle principale : entrées, caméras, pas fixes, dessin. |
| `ProcessInput()` | Appelle `ReadActions`, `ReadAxes`, `ReadLauncherKeys`, puis le clic sur l'oiseau et les gestes de l'`InputController`. |
| `ReadActions()` | Parcourt le **tableau de touches** `kKeyBindings` et détecte les **appuis** (enfoncée maintenant, pas avant). |
| `SetActionPressed()` | Met le bon champ `..._pressed` à vrai selon l'action. |
| `ReadAxes()` | Souris, molette, flèches : les axes des caméras. |
| `ReadLauncherKeys()` | Recopie les touches du lanceur (A/D/W/S/Q/E/1/2/3) depuis l'`InputController`. |
| `FixedTick(dt)` | Un pas de jeu complet (voir §1). |
| `ConsumePressedActions()` | Efface les appuis après un pas : ils ne comptent qu'une fois. |
| `UpdateLauncher(dt)` | Vise (seulement en partie, quand rien ne vole) puis recalcule le fantôme. |
| `UpdateGhost()` | Copie les obstacles et appelle `PredictUntilContact`. |
| `LaunchProjectile()` / `SpawnProjectile()` | Crée, enregistre et lance le projectile du bon type ; arme l'explosion si explosif. |
| `StepPhysics(dt)` | Forces des explosions → `PhysicsWorld::Step` → horloge des explosions → cages cassées → suppressions. |
| `FlushRemovals()` | Retire les corps du registre de forces **puis** les détruit. |
| `UpdateProjectileState(dt)` | Calcule `projectile_in_flight` et `world_is_quiet` ; la caméra FPS suit la balle. |
| `Restart()` | Nouvelle partie : désabonner, tout vider, reconstruire le niveau, réabonner. |
| `SubscribeListeners()` | Abonne dégâts, audio et explosions aux événements de collision. |
| `ResetLauncherAndCameras()` | Visée de départ (16 m/s, 26°) et caméras remises à zéro. |
| `OnCageDestroyed()` | Ajoute l'événement « cage détruite » au contexte + son de casse. |
| `Draw()`, `DrawScene()`, `DrawLauncher()`, `DrawTrajectory()`, `DrawHud()`, `DrawPlayingHud()` | Le dessin : sol, entités, courbe rouge, textes. |

### 3.2 Entrées et lanceur

| Fichier | Rôle |
|---|---|
| `input_snapshot.h` | La « photo » des entrées d'une frame : tableau `keys[]` du lanceur, axes des caméras, appuis Entrée / R / Espace / C. |
| `InputController.h/.cpp` | Tableau `raylibKeys` → `keys[]` (`capture()`), clic sur l'oiseau (`Selecting`), gestes TAP / HOLD / DRAG. |
| `Launcher.h/.cpp` | Angles et puissance du lanceur, bornés (yaw ±30°, pitch 5–55°, vitesse 8–22 m/s). `aim()` applique les touches, `shotSettings()` donne le tir. |
| `ShotSettings.h` | Les réglages d'un tir : origine, direction (longueur 1), vitesse, type de projectile. |
| `TrajectoryPredictor.h/.cpp` | Ancienne courbe (particule jusqu'au sol), gardée pour ses tests. |
| `ghost_trajectory.h/.cpp` | **Trajectoire fantôme** : `PredictUntilContact()` simule un corps Cyclone isolé contre des copies des obstacles et s'arrête au premier contact. |

### 3.3 Les entités (ce qui existe physiquement)

| Classe | Rôle et fonctions |
|---|---|
| `GameEntity` | Classe mère abstraite : possède un `cyclone::RigidBody`. `ConfigurePhysics(position)` (masse, inertie…), `RegisterPhysics(world)`, `Draw()`, `GetBody()`, `GetId()`. `SetupBody()` règle un corps (masse ≤ 0 = fixe). |
| `Projectile` | Compose une `CollisionSphere`. `Fire(shot)` donne position et vitesse. `ConfigureSphere()` calcule l'inertie 2/5 m r². |
| `StandardProjectile`, `HeavyProjectile`, `ExplosiveProjectile` | Seulement leur profil (masse, rayon, couleur) ; l'explosif répond `IsExplosive() = true`. |
| `Block` | Compose une `CollisionBox`. `Draw()` dessine la boîte **tournée** avec la matrice du corps (`rlgl`). `GetGhostObstacle()` la décrit au fantôme. |
| `PillarBlock`, `CubeBlock`, `CageBlock` | Leur profil ; la cage est fixe (masse infinie) et dessinée avec des barreaux. |

### 3.4 Qui possède quoi

| Fichier | Rôle |
|---|---|
| `entity_id.h` | Le « ticket » d'un objet : case + génération. |
| `object_pool.h` | Le « parking » à capacité fixe : `Create()`, `Get()`, `Destroy()`, `Clear()`, `ForEach()`. Une génération par case refuse les vieux tickets. |
| `scene_objects.h/.cpp` | **Propriétaire** de toutes les entités (`ObjectPool<GameEntity*, 64>`). `CreateEntity<T>(position)` n'accepte que des filles de `GameEntity`. `RequestRemove()` puis `FlushRemovals()` : destruction **différée**, après avoir retiré l'objet de la physique. `Clear()` vide tout. |
| `level_builder.h/.cpp` | Construit le niveau à partir d'un tableau de positions : `BuildReference()` (pilier, cube, cage de l'énoncé) et `BuildSiegeLevel()` (+ dominos, tour arrière, pyramide). |

### 3.5 La physique

| Fichier | Rôle |
|---|---|
| `physics_world.h/.cpp` | **Le seul** à faire avancer la physique. `RegisterSphere/RegisterBox` empruntent les corps, `UnregisterObject` les rend. `Step(dt)` : `Integrate` → `DetectContacts` (`DetectWithGround`, `DetectPair` selon les formes) → `RecordContacts` (copie + vitesse de choc) → `ResolveContacts` → publication des événements. `IsQuiet()` : tout est presque immobile. |
| `collision_event.h` | `CollisionEvent` (Enter / Exit, deux entités, vitesse) et l'interface `ICollisionListener`. |
| `collision_events.h/.cpp` | `CollisionEventGenerator::Generate()` transforme les contacts d'un pas en épisodes Enter/Exit (silence au repos, seuil 0,25 m/s). `CollisionEventDispatcher` : `Subscribe` (renvoie un jeton), `Unsubscribe`, `UnsubscribeAll`, `Publish`. |
| `damage_system.h/.cpp` | Listener : casse une cage sur un `Enter` ≥ 3 m/s, une seule fois, et demande sa suppression. `TakeBrokenCount()` dit au jeu combien de cages ont cassé. |
| `explosion_system.h/.cpp` | Listener : `Arm()` le projectile explosif, détonation au 1er choc ≥ 2 m/s, `ApplyForces()` avant la physique, `Update()` après (horloges, nettoyage), `ForgetBody()` avant de détruire un corps. |
| `cyclone/.../fgen.h/.cpp` | L'`Explosion` de Cyclone (3 phases) et le `ForceRegistry` complété (`remove`, `removeBody`, `removeGenerator`, `clear`). |

### 3.6 Les règles du jeu

| Fichier | Rôle |
|---|---|
| `game_context.h` | Les **données** de la partie : projectiles, cages, score, résultat, drapeaux de demande, minuteries de défaite. |
| `i_game_state.h` | L'interface des états : `OnEnter`, `OnExit`, `Update` (renvoie l'état suivant), `GetId`. |
| `game_state_machine.h/.cpp` | `Start()` (entrée unique dans Start), `TransitionTo()` (OnExit puis OnEnter, ignore les transitions inutiles), `Update()`. |
| `start_state.cpp` | Remet tout à zéro et demande la reconstruction ; Entrée lance la partie. |
| `playing_state.cpp` | `HandleFire`, `HandleCageDestroyed` (victoire, doublons ignorés), `HandleLoseCheck` (1 s de calme ou 5 s max). |
| `game_over_state.cpp` | Son de victoire/défaite à l'entrée ; R ramène au départ. |

### 3.7 Caméras

| Fichier | Rôle |
|---|---|
| `i_camera_controller.h/.cpp` | Classe mère : `GetCamera()` écrit **une fois**, à partir de `GetPosition()` / `GetTarget()` des filles. |
| `static_camera`, `orbit_camera`, `free_camera`, `fps_camera` | Fixe (perspective ou orthographique), orbitale (souris, molette), libre (accélération), derrière le projectile. |
| `camera_manager.h/.cpp` | Tableau de caméras, touche **C** pour la suivante. |

### 3.8 Audio

| Fichier | Rôle |
|---|---|
| `sound_bank.h/.cpp` | `IAudioSink` (interface) et `SoundBank` : 5 sons **calculés** au chargement, joués avec raylib. |
| `audio_feedback.h/.cpp` | Les règles : impact sur un vrai choc, tir, casse de cage une seule fois, victoire/défaite. |

---

## 4. Les touches

| Touche (clavier AZERTY) | Action |
|---|---|
| Entrée | jouer |
| Q / D | viser à gauche / à droite |
| Z / S | viser plus haut / plus bas |
| A / E | moins / plus de puissance |
| 1 / 2 / 3 | projectile standard / lourd / explosif |
| Espace | tirer |
| C | caméra suivante |
| R | menu / recommencer |
| clic droit + souris, molette | caméra orbitale |
| flèches, Page haut / Page bas | caméra libre |

## 5. Les tests (dossier `tests/`)

| Fichier | Ce qu'il teste |
|---|---|
| `object_pool_test` | Pool : capacité, générations, adresses stables, `Clear`. |
| `*_camera_test`, `camera_manager_test` | Caméras et tableau de caméras. |
| `launcher_test` | Lanceur : angles, limites, touches. |
| `projectile_test` | Usine d'entités, profils, vitesse initiale, chute, sol. |
| `tower_test` | Profils des blocs, tour stable, choc entre boîtes, rotation sur choc décentré. |
| `cage_test` | Seuil de casse, casse unique, cage silencieuse au repos, casse directe, **réaction en chaîne**. |
| `physics_world_test` | Enregistrement, un pas par appel, silence au repos, `Enter` sur choc, désabonnement. |
| `ghost_trajectory_test` | Trajectoire fantôme (T01 à T04). |
| `*_state_test`, `game_state_machine_test`, `game_controller_test` | Machine à états. |
| `audio_test` | Sons déclenchés une seule fois. |
| `explosion_test`, `explosive_test` | Les 3 forces, l'horloge, le registre ; le projectile explosif. |

Lancer les tests : choisir `SiegeLabTests` comme projet de démarrage puis
F5, ou lancer `bin/Debug/SiegeLabTests.exe`.
