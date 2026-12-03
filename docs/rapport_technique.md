# Siege Lab — Rapport technique

**Projet** : jeu de destruction 3D (raylib) dont toute la physique est
calculée par la bibliothèque Cyclone (corps rigides, collisions, contacts).
**Langage** : C++20 · Visual Studio (premake) · GoogleTest.

## 1. Résultat

Le joueur vise depuis un lanceur fixe (angles + puissance), choisit un
projectile (standard, lourd, explosif) et tire. Les projectiles et les
blocs (piliers, cubes) sont de **vrais corps rigides Cyclone** : ils
tombent, tournent, s'empilent et se renversent. Le but est de détruire
**la cage**, directement ou **indirectement** (un cube qui tombe dessus).
Le niveau contient plusieurs tours et une rangée de piliers en dominos
pour les réactions en chaîne. Trois états de jeu (départ, partie, fin),
5 caméras, des sons, et **95 tests automatiques** (Debug et Release).

## 2. Architecture

```
main ─► GameController ─┬─ InputController + tableau de touches ─► InputSnapshot
                        ├─ Launcher ─► ShotSettings ─► GhostTrajectory (aperçu)
                        ├─ GameStateMachine ─► Start / Playing / GameOver (+ GameContext)
                        ├─ SceneObjects (POSSÈDE les entités, ObjectPool)
                        ├─ PhysicsWorld (EMPRUNTE corps et formes, fait le pas)
                        │     └─ CollisionEventGenerator ─► Dispatcher ─► listeners
                        ├─ DamageSystem, AudioFeedback, ExplosionSystem (listeners)
                        └─ CameraManager ─► 5 caméras · SoundBank
```

Trois responsabilités sont séparées, comme demandé :
- **physique** : `PhysicsWorld`, les entités, Cyclone ;
- **règles du jeu** : la machine à états et `GameContext`, testables sans
  physique ni fenêtre ;
- **entrées et rendu** : `GameController`, `InputController`, les caméras.

**Propriété des objets.** `SceneObjects` possède toutes les entités dans
un `ObjectPool<GameEntity*, 64>` à capacité fixe : les adresses des corps
ne bougent jamais (Cyclone garde des pointeurs). Chaque case a une
**génération** : un ancien `EntityId` est refusé après destruction. Pas de
`unique_ptr` (consigne du cours) : `new` / `delete` avec un destructeur
virtuel dans `GameEntity`. La destruction est **différée** : on demande
pendant le pas (`RequestRemove`), on détruit après (`FlushRemovals`), en
retirant d'abord l'objet de la physique et du registre de forces.

## 3. Intégration de Cyclone

**Pas fixe** de 1/60 s avec un accumulateur (au plus 0,25 s rattrapé par
frame) : la partie est identique à 30, 60 ou 144 FPS. Un pas de jeu :

1. lanceur et machine à états (tir demandé ?) ;
2. forces des explosions (`ForceRegistry::updateForces`) ;
3. `PhysicsWorld::Step` : intégration de chaque corps dynamique → mise à
   jour des formes (`calculateInternals`) → détection des contacts → copie
   des contacts → résolution (`ContactResolver`, 100/100 itérations) →
   événements de collision ;
4. horloge des explosions, cages cassées, suppressions différées ;
5. état du jeu (projectile en vol ? monde calme ?).

Le `PhysicsWorld` est le **seul** endroit qui fait avancer la physique :
pas de double intégration.

## 4. Formes de collision

| Objet | Forme Cyclone | Masse | Taille | Remarque |
|---|---|---|---|---|
| Projectile standard | `CollisionSphere` | 1 kg | r = 0,28 m | inertie 2/5 m r² |
| Projectile lourd | `CollisionSphere` | 2 kg | r = 0,36 m | |
| Projectile explosif | `CollisionSphere` | 1,5 kg | r = 0,32 m | explose au 1er choc |
| Pilier | `CollisionBox` | 3 kg | 1 × 3 × 1 m | demi-taille (0,5 ; 1,5 ; 0,5) |
| Cube | `CollisionBox` | 1,5 kg | 1 × 1 × 1 m | |
| Cage | `CollisionBox` | infinie (fixe) | 0,7 × 1,3 × 1 m | une seule boîte |
| Sol | `CollisionPlane` | — | y = 0 | |

Inertie des boîtes : `setBlockInertiaTensor`. Gravité −9,81 m/s²,
frottement 0,5, restitution 0, amortissement 0,98 / 0,85. Paires testées :
sphère–sol, boîte–sol, sphère–sphère, sphère–boîte, boîte–boîte. Deux
objets fixes ne sont jamais testés entre eux (la cage posée au sol ne
crée aucun contact). Le rendu suit la position **et la rotation** de
chaque corps (`getGLTransform` + `rlgl`).

## 5. Chocs, événements et seuil de dégâts

Avant la résolution, chaque contact est **copié** (`ContactSnapshot`) avec
sa **vitesse de rapprochement** : la vitesse relative des deux points de
contact (vitesse linéaire + rotation × bras de levier) projetée sur la
normale. Le `CollisionEventGenerator` regroupe les contacts par paire
d'objets et produit des **épisodes** :
- `Enter` quand une paire commence à se toucher avec une vitesse
  ≥ 0,25 m/s ;
- `Exit` quand elle se sépare (seulement si son `Enter` a été annoncé).

Un objet posé au repos ne produit donc **aucun** événement (vérifié par un
test de 5 s). Les événements sont publiés à des **listeners** abonnés
(patron Observateur) : `DamageSystem`, `AudioFeedback`, `ExplosionSystem`.

**Seuil de dégâts** : la cage casse sur un `Enter` d'au moins **3 m/s**,
une seule fois, **quel que soit l'objet** qui la touche (projectile ou
cube). Un frôlement ou un objet posé dessus ne compte pas, puisque ce
n'est pas un `Enter` assez fort.

**Écart assumé avec l'énoncé (M7)** : l'énoncé propose de modifier le
résolveur de Cyclone pour lire les vitesses après sa préparation interne.
Nous calculons la même vitesse **juste avant** d'appeler le résolveur, à
partir des corps : même information, sans toucher au solveur. Seule
modification de Cyclone pour cette partie : le bug de comptage de
`boxAndHalfSpace` (autorisé par l'énoncé).

## 6. Trajectoire fantôme

Avant le tir, un **corps Cyclone isolé** est simulé pas à pas contre des
**copies** des obstacles (boîtes) et le sol. La courbe s'arrête au
**premier vrai contact**, marqué par une petite sphère. Rien du monde réel
n'est modifié (test dédié).

## 7. L'explosion

Générateur de forces Cyclone (`Explosion`, dans `fgen.h/.cpp`) en trois
phases : **implosion** (courte aspiration vers le centre), **onde de
choc** (coquille qui s'éloigne, profil en plateau + rampes, affaiblie avec
le temps et selon la vitesse radiale du corps), **convection** (colonne
qui pousse vers le haut). **Une horloge par explosion**, avancée une fois
par pas par le jeu, jamais dans `updateForce` (sinon elle vieillirait plus
vite avec plus d'objets). En jeu : le projectile explosif détone **une
fois** à son premier choc ≥ 2 m/s ; l'explosion est enregistrée avec les
corps dynamiques vivants ; une fois expirée, elle est retirée du registre
**avant** d'être détruite. La cage n'est jamais cassée par l'explosion
elle-même, seulement par les objets projetés (règle de dégâts normale).

## 8. Règles du jeu et audio

Patron **State** : `StartState`, `PlayingState`, `GameOverState` et une
`GameStateMachine` qui seule fait les transitions (`OnExit` puis `OnEnter`,
une fois chacun, transitions inutiles ignorées). Victoire = cage détruite.
Défaite = plus de projectile **et** monde calme depuis 1 s, ou 5 s
d'attente au maximum (une boîte qui tremble ne bloque pas le jeu). Un
seul projectile à la fois. **R** reconstruit tout : désabonnement,
historique des contacts vidé, entités détruites, niveau reconstruit,
réabonnement unique.

Sons générés par calcul (aucun fichier externe), joués via une interface
`IAudioSink`, ce qui permet de les tester sans carte son.

## 9. Tests

95 tests GoogleTest, sans fenêtre, avec le vrai Cyclone :

| Domaine | Exemples |
|---|---|
| Pool, entités | capacité, générations, usine contrainte (`CreateEntity<int>` refusé) |
| Caméras, lanceur | orbite (C01–C05), remplacement (CAM06), angles et limites du lanceur |
| Projectile, tour | vitesse initiale, chute libre, pas de traversée du sol, tour stable 13 s, rotation sur choc décentré |
| Cage, chaîne | seuil 2,9 / 3,0 m/s, une seule casse, destruction différée, **cube qui casse la cage sans que le projectile la touche** |
| PhysicsWorld | enregistrement, un pas par appel, silence au repos, `Enter` sur choc, désabonnement |
| Fantôme | arrêt au sol au pas 61, arrêt sur la boîte au pas 32, monde réel intact |
| États, audio | GS01–GS05, GS07–GS09 (cycle de vie, victoire, défaite, softlock), AU01–AU03 |
| Explosion | EX01–EX14 + détonation unique du projectile explosif |

Le test de réaction en chaîne reproduit le scénario audité de l'énoncé :
le cube touche la cage au **pas 73 à 5,58 m/s** (référence : pas 73,
≈ 5,56 m/s).

## 10. Un bug difficile : la cage « fixe » qui ne l'était pas

**Symptôme** : une cage fixe posée au sol générait 4 contacts par pas
avec le sol, et le test de réaction en chaîne échouait.
**Cause** : dans Cyclone, `RigidBody::hasFiniteMass()` renvoie
`inverseMass >= 0`, donc **vrai aussi pour une masse infinie**
(inverseMass = 0). Notre code croyait la cage mobile.
**Correction** : tester `getInverseMass() > 0` pour reconnaître un corps
dynamique.

Un second réglage a été validé par les chiffres : avec une restitution de
0,1, la balle rebondissait sur le pilier et touchait la cage. Avec la
restitution 0 demandée par l'énoncé, on retrouve exactement le scénario
de référence (pas 73, 5,58 m/s).

## 11. Limites connues

- Les scènes physiques F1–F4 (friction, forces, joints) ne sont pas faites.
- Certains tests de l'énoncé sont couverts par des tests équivalents
  plutôt que reproduits à l'identique.
- Les fichiers du lanceur (branche S1) gardent leur style d'origine.

## 12. Licence

Cyclone Physics : Copyright (c) Icosagon 2003, distribué sous sa licence
d'origine ; les en-têtes de copyright des fichiers fournis sont conservés.
raylib : licence zlib. GoogleTest : licence BSD-3. Aucun élément de la
marque *Angry Birds* n'est utilisé ; les sons sont générés par le jeu.
