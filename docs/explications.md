# Siege Lab — Machine à états (M10), audio (M11) et explosion (03) : choix et explications

Ce document explique **ce qui a été fait, comment, et surtout pourquoi**,
pour pouvoir le défendre à l'oral. Il couvre aussi les retours du prof
(pool, caméras, tableau de touches) et ce qui reste à faire.

---

## 1. Vue d'ensemble

```
main.cpp
 └─ GameController              (le chef d'orchestre : possède tout)
     ├─ SoundBank               (les vrais sons, raylib)
     ├─ AudioFeedback           (décide QUAND jouer un son)
     ├─ 5 caméras + CameraManager
     ├─ StartState / PlayingState / GameOverState   (les 3 états)
     ├─ GameStateMachine        (sait dans quel état on est)
     ├─ GameContext             (les DONNÉES de la partie)
     └─ InputSnapshot           (la « photo » des touches de la frame)
```

**Le main** ne fait plus que : ouvrir la fenêtre, ouvrir la carte son,
créer un `GameController`, appeler `Run()`, puis tout refermer dans le bon
ordre. *(Demande du prof : « presque rien dans le main ».)*

**Une frame de jeu** (`GameController::Run`) :
1. `ProcessInput()` : on lit le clavier et la souris **une seule fois**, et
   on range tout dans `m_input` (un `InputSnapshot`).
2. Les caméras bougent (à chaque frame, comme la souris).
3. La logique de jeu avance par **pas fixes de 1/60 s** (`FixedTick`).
4. `Draw()` : on dessine.

---

## 2. La machine à états (M10)

### 2.1 Le pattern « State » : pourquoi ?

Le jeu a 3 situations très différentes : le menu (`Start`), la partie
(`Playing`), la fin (`GameOver`). Chacune réagit différemment aux mêmes
touches : Espace tire en `Playing` mais ne fait rien ailleurs ; R ramène au
menu depuis `Playing` ou `GameOver`, etc.

**Sans pattern**, on aurait un gros `switch (etat)` dans chaque fonction,
qui grossit à chaque nouvelle règle. **Avec le pattern State**, chaque état
est une classe qui ne contient **que ses propres règles**. Ajouter un état
= ajouter une classe, sans toucher aux autres.

C'est exactement le diagramme de l'énoncé : une interface `IGameState`,
3 classes qui l'implémentent, et une `GameStateMachine`.

### 2.2 Les rôles de chacun

| Classe | Rôle | Ce qu'elle NE fait PAS |
|---|---|---|
| `IGameState` | L'interface : `OnEnter`, `OnExit`, `Update`, `GetId` | Aucun code (que des `= 0`) |
| `StartState` | Remet la partie à zéro, attend Entrée | Ne tire pas |
| `PlayingState` | Tir, victoire, défaite | Ne crée pas le projectile elle-même |
| `GameOverState` | Affiche le résultat, joue le son, attend R | Ne tire plus |
| `GameStateMachine` | Sait où on est, fait les transitions | Ne connaît aucune règle de jeu |
| `GameContext` | Les **données** de la partie | Aucune logique |

### 2.3 Choix n°1 : l'état DEMANDE, la machine FAIT

`Update()` d'un état **renvoie** l'identifiant de l'état suivant
(`GameStateId`) :
- il renvoie son propre id (`GetId()`) → on reste ;
- il renvoie un autre id → la machine change d'état.

**Pourquoi ?** Un état ne doit jamais changer d'état lui-même : sinon,
plusieurs endroits du code pourraient faire des transitions, et on
perdrait le contrôle de l'ordre des `OnEnter` / `OnExit`. Ici, **une seule
fonction** fait les transitions : `GameStateMachine::TransitionTo`.

### 2.4 Choix n°2 : `TransitionTo` est blindée

```
TransitionTo(next) :
  si next == état actuel      -> ne rien faire     (test GS08)
  si déjà en train de changer -> ne rien faire     (réentrance)
  OnExit(ancien)  puis  OnEnter(nouveau)           (test GS07)
```

- **Transition vers le même état** : ignorée, pour qu'un `OnEnter` ne soit
  jamais rappelé par erreur (sinon : reset de la partie, son rejoué...).
- **Réentrance** : si un jour un `OnEnter` demandait lui-même une
  transition, on rentrerait dans `TransitionTo` alors qu'on y est déjà, et
  l'ordre des appels serait cassé. Le drapeau `m_is_transitioning` l'empêche.
- **`Start()`** n'appelle `OnEnter` qu'une fois, même appelée deux fois.

### 2.5 Choix n°3 : un `GameContext` séparé des états

Les états ne gardent presque aucune donnée : tout est dans `GameContext`
(projectiles restants, cages, score, résultat, minuteries...), que la
machine leur passe à chaque appel.

**Pourquoi ?**
- **Le résultat (victoire/défaite) est une donnée, pas un 4e état** :
  c'est imposé par l'énoncé. `GameOverState` lit `context.result`.
- **Remettre à zéro est trivial** : `StartState::OnEnter` fait
  `context = GameContext{}`, et toutes les valeurs reviennent à celles
  écrites dans `game_context.h`. Impossible d'oublier un champ.
- **Testable sans fenêtre** : un test crée un contexte, le remplit à la main
  (« 0 projectile, 1 cage... »), fait avancer la machine, et vérifie.

### 2.6 Choix n°4 : les « drapeaux de demande »

`PlayingState` ne connaît ni Cyclone ni les projectiles : quand le joueur
tire, elle met `context.fire_requested = true`. Au même pas, le
`GameController` voit le drapeau, crée le projectile, et remet le drapeau à
`false`. Même principe pour `reset_requested` (reconstruire la scène).

**Pourquoi ?** Les états restent de la **pure logique de jeu**, testables
sans physique. Et le jour où le vrai projectile de la branche S1 arrive, on
ne modifie que `GameController::LaunchProjectile`, pas les états.

### 2.7 Les règles de `PlayingState`, dans l'ordre

À chaque pas :
1. **R** → retour au menu.
2. **Espace** → s'il reste des projectiles : un de moins, `fire_requested`,
   `projectile_in_flight`, et le son de tir.
3. **Cage détruite** → victoire. Les événements arrivent dans un compteur
   (`pending_cage_destructions`) ; un doublon pour une cage déjà comptée ne
   rapporte rien (GS02).
4. **Défaite** → seulement s'il n'y a plus de projectile en réserve ET plus
   rien en vol. Deux minuteries :
   - `rest_time` : depuis combien de temps **tout est calme sans
     interruption** (repart à 0 dès que quelque chose bouge) → défaite à
     1 s (GS03) ;
   - `settling_time` : depuis combien de temps on attend, quoi qu'il
     arrive → défaite à 5 s maximum (GS09).

**Pourquoi la victoire avant la défaite ?** Si la cage tombe au moment où
le dernier projectile s'arrête, le joueur a gagné : c'est plus juste.

**Pourquoi la minuterie de 5 s ?** Avec une vraie physique, une boîte peut
trembler indéfiniment (micro-vibrations). Sans limite, le jeu resterait
bloqué en `Playing` pour toujours (« softlock »).

### 2.8 Les appuis de touches et le pas fixe

**« pressed » vs « down »** : `IsKeyDown` est vrai **tant que** la touche
est enfoncée. Un « appui » (pressed) n'est vrai qu'à **la frame où elle
vient d'être enfoncée**. On le calcule nous-mêmes :

```
appui = enfoncée_maintenant ET PAS enfoncée_à_la_frame_d'avant
```

D'où `m_was_down` dans le `GameController`. Résultat : maintenir Espace
10 frames = 1 seul tir (GS05, AU01).

**Le pas fixe** (énoncé : `dt = 1/60 s`) : on accumule le temps réel des
frames, et on fait autant de pas de 1/60 s qu'il « rentre » dedans. À
30 FPS → 2 pas par frame ; à 144 FPS → souvent 0. **La partie va à la même
vitesse sur tous les PC**, et la physique sera la même partout (PR05).

**Le piège évité** : à 144 FPS, une frame peut n'avoir **aucun** pas de jeu.
Si on effaçait les appuis à chaque frame, un appui sur Entrée tombé sur
cette frame serait perdu. Donc : les appuis s'**accumulent** jusqu'au
prochain pas, et c'est `FixedTick` qui les **consomme** (les remet à
`false`) — une seule fois, même s'il y a 2 pas dans la frame.

**Limite de 0.25 s** : si une frame dure très longtemps (point d'arrêt dans
le débogueur...), on ne rattrape pas des centaines de pas d'un coup.

### 2.9 Le tableau de touches (demande du prof)

Au lieu d'un `if (IsKeyPressed(KEY_...))` par touche, il y a **un tableau** :

```cpp
constexpr KeyBinding kKeyBindings[] = {
    {KEY_ENTER, InputAction::kStart},
    {KEY_R,     InputAction::kRestart},
    {KEY_SPACE, InputAction::kFire},
    {KEY_C,     InputAction::kNextCamera},
    {KEY_K,     InputAction::kDebugDestroyCage},  // temporaire
};
```

Une seule boucle le parcourt (`ReadActions`). **Changer une touche = changer
une ligne.** Plus aucun `IsKeyPressed` dans le projet.

---

## 3. L'audio (M11)

### 3.1 Trois classes, trois rôles

| Classe | Rôle |
|---|---|
| `IAudioSink` | L'interface « là où partent les ordres de son » : `Play(SoundId)` |
| `SoundBank` | La vraie : fabrique et joue les sons avec raylib |
| `AudioFeedback` | Les **règles** : quel son, quand, combien de fois |

**Pourquoi séparer ?** Les tests tournent **sans carte son** (énoncé :
« audio commands, no audio device »). Grâce à l'interface `IAudioSink`, le
jeu branche la vraie `SoundBank`, et les tests une `FakeAudioSink` qui
**compte** les ordres (« 1 seul son de tir ? »). C'est la même idée que la
`FakeCameraController` des tests de caméras : on teste la **décision**, pas
le haut-parleur.

### 3.2 Les règles « un seul son »

| Règle | Où | Comment |
|---|---|---|
| 1 tir = 1 son (AU01) | `PlayingState::HandleFire` | appelé seulement sur un **appui** accepté |
| Cage cassée : 1 son (AU02) | `AudioFeedback::OnCageBroken` | un booléen `m_cage_break_played`, remis à `false` à chaque nouvelle partie (`Reset`) |
| Victoire/défaite : 1 son (AU03) | `GameOverState::OnEnter` | `OnEnter` n'est appelée qu'**une** fois par entrée dans l'état ; jamais dans `Update` |
| Impact : pas de bruit au repos | `AudioFeedback::OnCollision` | seulement phase `Enter` **et** vitesse ≥ 2 m/s |

### 3.3 Comment les états parlent à l'audio

`PlayingState` et `GameOverState` reçoivent un **pointeur** vers
`AudioFeedback` dans leur constructeur (il peut être `nullptr` : dans les
tests de M10, pas de son). Ils ne le possèdent pas : il appartient au
`GameController`.

**Pourquoi un pointeur et pas une référence ?** Les conventions du cours
interdisent de garder une référence reçue en paramètre.
**Pourquoi pas dans `GameContext` ?** `StartState` remet le contexte à neuf
(`context = GameContext{}`) : le pointeur serait effacé à chaque partie.

### 3.4 Des sons fabriqués par calcul

`SoundBank` ne lit pas de fichiers `.wav` : elle **calcule** chaque son au
chargement (une onde qui glisse d'une fréquence à une autre, plus un peu de
bruit, avec un volume qui baisse jusqu'à 0 pour éviter un « clic »).

- Tir : aigu qui descend (« fiou ») ;
- Impact : grave + bruit (« boum ») ;
- Cage : beaucoup de bruit (fracas) ;
- Victoire : note qui monte ; défaite : note qui descend.

**Pourquoi ?** Rien à télécharger, pas de droits d'auteur, aucun fichier qui
pourrait manquer chez le prof. Pour mettre de vrais sons plus tard : changer
`Load()` pour utiliser `LoadSound("sounds/tir.wav")`.

### 3.5 L'ordre d'ouverture / fermeture (énoncé M11)

```
InitWindow -> InitAudioDevice -> [GameController : Load ... Unload] -> CloseAudioDevice -> CloseWindow
```

Le `GameController` est créé dans un bloc `{ }` du main : il est détruit
**avant** `CloseAudioDevice()`, donc ses sons sont libérés avant la
fermeture de la carte son. `SoundBank::Load()` ne fait rien si la carte son
n'est pas prête (cas des tests).

### 3.6 Les événements de collision

`collision_event.h` contient `CollisionEvent` et `ICollisionListener`,
**écrits exactement comme dans le diagramme de l'énoncé** (phase
Enter/Exit, les deux entités, la vitesse d'impact). C'est la partie
physique (branche S1) qui les **publiera** ; `AudioFeedback` les **écoute**
déjà. À la fusion, la physique n'aura qu'à s'en servir.

---

## 4. Les retours du prof (déjà appliqués)

### 4.1 L'ObjectPool simplifié
- **Plus de `Create(Args&&... _args)`** : `Create()` sans paramètre. On
  occupe une case, puis on la remplit avec `*pool.Get(id) = valeur;`.
- **Plus de `std::optional`** : remplacé par un `bool is_alive` par case.
  L'énoncé voulait stocker des `std::unique_ptr<GameEntity>` (que
  `optional` permettait de gérer) ; le prof les interdit, donc le pool
  stockera des `GameEntity*` (une case vide = `nullptr`).
- **Le principe ne change pas** : capacité fixe, adresses stables, et une
  **génération** par case pour refuser les vieux identifiants (voir P01 à
  P05).

### 4.2 Les caméras
- **`camera_utils` supprimé.**
- **Un seul `GetCamera()`**, écrit dans `ICameraController` : chaque caméra
  fournit seulement `GetPosition()` et `GetTarget()`. C'est le pattern
  « Template Method » : la mère fait le travail commun, les filles donnent
  les détails.
- **Le tableau de caméras** : `CameraManager::AddCamera()` + la touche **C**
  qui passe à la suivante (le modulo `%` fait reboucler à la première).
- **`OrbitCamera::SetStartAngles()`** : l'orbitale retient sa vue de départ,
  pour que `Reset()` (appelé à chaque nouvelle partie) la remette là, et
  pas au ras du sol.

---

## 5. Ce qui est TEMPORAIRE (en attendant la branche S1)

Tout est marqué `TEMPORAIRE` dans `game_controller.cpp` :

| Temporaire | Remplacé par |
|---|---|
| Faux vol de 1.5 s après un tir (`LaunchProjectile`, `UpdateTemporaryProjectile`) | Le vrai projectile Cyclone (Launcher + Projectile de S1) |
| `world_is_quiet` toujours vrai | « tous les corps ont une vitesse presque nulle » |
| Touche **K** = « cage détruite » | L'événement envoyé par le `DamageSystem` (M8) |
| Cage dessinée en fil de fer rouge | Le vrai `CageBlock` (M8) |

---

## 6. Les tests

| Fichier | Tests |
|---|---|
| `game_state_machine_test.cpp` | GS07 (ordre exact des OnEnter/OnExit), GS08 (pas d'appel inutile) |
| `start_state_test.cpp` | GS01 + bonus (remise à zéro) |
| `playing_state_test.cpp` | GS02, GS03, GS05, GS09 + bonus (doublon dans le même pas) |
| `game_over_state_test.cpp` | GS04 (partie états) + bonus (R en pleine partie) |
| `game_controller_test.cpp` | Le constructeur démarre la machine, l'événement cage est mis en file |
| `audio_test.cpp` | AU01, AU02, AU03 + 2 bonus (impacts, Reset) |

**Restent à écrire après la fusion** : GS04 « partie objets » (anciens
`EntityId` invalides) et GS06 (un seul abonné après 3 resets) — ils ont
besoin de `SceneObjects` et du `DamageSystem`.

---

## 7. Questions probables à l'oral (et réponses)

**« Pourquoi une machine à états plutôt que des if ? »**
Chaque état a ses propres règles dans sa propre classe ; ajouter un état ne
touche pas aux autres ; et on peut tester chaque état seul.

**« Comment garantissez-vous qu'un OnEnter n'est appelé qu'une fois ? »**
Une seule fonction fait les transitions (`TransitionTo`). Elle ignore les
transitions vers l'état actuel et les transitions déclenchées pendant une
autre (réentrance). Le test GS07 vérifie la liste exacte des appels.

**« Pourquoi la victoire/défaite n'est-elle pas un état ? »**
C'est l'énoncé, et c'est logique : l'écran de fin a le même comportement
dans les deux cas (afficher, jouer un son, attendre R). Seule la donnée
change, donc c'est une donnée (`GameResult`) dans le contexte.

**« Comment évitez-vous de bloquer le jeu si une boîte vibre ? »**
Deux minuteries : il faut 1 s de calme continu, OU 5 s maximum d'attente.

**« Pourquoi un pas fixe ? »**
Pour que la partie (et la physique) soit identique à 30, 60 ou 144 FPS.

**« Comment testez-vous l'audio sans carte son ? »**
Une interface `IAudioSink` : le jeu branche la vraie `SoundBank`, les tests
une fausse qui compte les ordres.

**« Pourquoi des pointeurs et pas des références dans les constructeurs ? »**
Règle des conventions : on ne garde jamais une référence reçue en
paramètre. Les objets pointés appartiennent au `GameController`, qui vit
plus longtemps que tout le reste.

**« Pourquoi pas de unique_ptr dans le pool ? »**
Consigne du prof (les conventions interdisent les pointeurs intelligents).
Le pool stocke des pointeurs bruts ; c'est `SceneObjects` qui fera
`new`/`delete`, et le destructeur virtuel de `GameEntity` garantit que la
bonne classe fille est détruite.

---

## 8. Fusion avec la branche S1 (points d'attention)

1. **`input_snapshot.h`** : S1 a un tableau `keys[]` + `select_fire_pressed`
   ; ici, `start_pressed` / `restart_pressed` / `fire_pressed`. Garder UN
   seul nom pour le tir, et UN seul tableau de touches (celui de
   l'`InputController` de S1 ou `kKeyBindings` ici).
2. **Caméras** : S1 a encore l'ancien `camera_utils` et l'ancien
   `GetCamera` dans chaque caméra → garder la version de cette branche.
3. **`main.cpp`** : S1 a tout son code dans le main (lanceur, trajectoire)
   → le déplacer dans `GameController` (dans `FixedTick` pour la visée,
   `DrawScene` pour la trajectoire).
4. **`GameENtity.h/.cpp` à la racine du repo** (S1) : à déplacer dans
   `SiegeLab_Library/` et à renommer selon les conventions.
5. Relancer `build-VisualStudio2026.bat` puis vérifier que **tous** les
   tests passent.

---

## 9. L'explosion (énoncé 03)

### 9.1 Ce que c'est

Une explosion est un **générateur de forces** Cyclone (`cyclone::Explosion`,
dans `fgen.h` / `fgen.cpp`). À chaque pas, pour chaque corps qui lui est
associé, elle calcule une force selon **où est le corps** et **depuis
combien de temps l'explosion a eu lieu**, puis la donne à Cyclone avec
`addForce()`. C'est ensuite Cyclone qui fait bouger le corps (`integrate`) :
l'explosion ne touche jamais directement à la position ni à la vitesse.

**Pourquoi modifier Cyclone ?** L'énoncé le demande explicitement pour cette
partie (`fgen.h`, `fgen.cpp`). Le code ajouté suit le style de Cyclone
(noms en `camelCase`, commentaires en anglais) pour rester cohérent avec
le reste de la bibliothèque.

### 9.2 Les trois phases dans le temps

```
t = 0         Ti                         Ti + Tc            Ti + Tv
|--implosion--|------onde de choc---------|
              |------------convection----------------------|
```

- **Implosion** (de 0 à `Ti`) : un court « aspirateur » vers le centre.
- **Onde de choc** (de `Ti` à `Ti + Tc`) : une coquille qui s'éloigne du
  centre et pousse les objets vers l'extérieur.
- **Convection** (de `Ti` à `Ti + Tv`) : une colonne d'air chaud qui
  pousse vers le haut. Elle commence en même temps que l'onde de choc : les
  deux se **superposent** (test EX09 : 40 N + 18 N = 58 N).

L'explosion est terminée à `Ti + max(Tc, Tv)` (`totalDuration()`,
`hasExpired()`).

### 9.3 Les calculs communs

Pour un corps en `P` et une détonation en `C` :
- `delta = P - C`, le vecteur du centre vers le corps ;
- `d = |delta|`, la distance ;
- `n = delta / d`, la direction « vers l'extérieur » (longueur 1).

**Au centre exact (d presque 0), il n'y a pas de direction** : on ne met
aucune force radiale, plutôt que d'inventer une direction (diviser par 0
donnerait NaN).

### 9.4 Implosion

Force = **−F_i × n** (le moins la fait pointer vers le centre), seulement si :
- on est dans la phase (`0 <= t < Ti`, fin exclue) ;
- le corps est dans la coquille `r_min <= d <= r_max` (bornes incluses).

`r_min` existe pour ne pas aspirer les objets **à travers** le centre.

**Détail technique** : `d` est calculée avec une racine carrée en `float`,
donc un corps posé « pile » à 0.2 m peut tomber à 0.19999999 m. Les bornes
incluses sont donc comparées avec une marge minuscule (`1e-5` m).

### 9.5 Onde de choc

C'est la partie la plus riche. La force est le produit de 4 morceaux :

```
F = F_c × g × q_c × q_v × n
```

**1. `g` : où est l'onde (profil spatial, entre 0 et 1).**
L'avant de l'onde est à `b = vitesse × âge`. Il y a 5 zones :

```
        0        rampe       plateau = 1       rampe        0
  ------|---------/‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾\---------|------> distance
      b - w       b                     b + w        b + 2w
```

Avec `w` l'épaisseur. Les rampes évitent un saut brutal de force.

**2. `q_c = 1 − âge / Tc` : l'onde faiblit avec le temps.**

**3. `q_v` : la vitesse du corps.**
`v_r = vitesse · n` est la vitesse « en s'éloignant du centre ».
`q_v = 1 − v_r / vitesse_onde`, bloqué entre 0 et 3 :
- un corps immobile : `q_v = 1` ;
- un corps qui fuit déjà aussi vite que l'onde : `q_v = 0` (l'onde ne le
  rattrape pas, ça évite de l'accélérer à l'infini) ;
- un corps qui revient vers le centre : jusqu'à `q_v = 3` (il « rentre »
  dans l'onde). Le plafond 3 est une limite de jeu pour rester stable ;
- une vitesse **sur le côté** ne compte pas (`v_r = 0`) : test EX07.

**4. Pourquoi l'épaisseur doit être assez grande :** l'onde avance par
sauts de `vitesse × dt` à chaque pas. Si elle est plus fine que ça, elle
peut « sauter par-dessus » un objet entre deux pas. D'où la règle
`w >= vitesse × dt` (vérifiée sur les valeurs par défaut, test EX01).

**Choix** : la force est appliquée au centre de masse (`addForce`), donc
sans rotation. L'énoncé rend la rotation optionnelle.

### 9.6 Convection

Une colonne verticale (un **cylindre**) au-dessus de la détonation, de
rayon `R` et de hauteur `H`. Dedans, la force est **vers le haut** :

```
F = F_v × (1 − distance_horizontale / R) × (1 − âge / Tv)    (vers +Y)
```

Elle est plus forte au centre de la colonne et diminue avec le temps.
Contrairement aux deux autres phases, **elle agit aussi au centre exact**,
car sa direction (vers le haut) ne dépend pas de la position (test EX08).

### 9.7 Choix clé : UNE horloge par explosion

Le registre de forces (`ForceRegistry::updateForces`) appelle
`updateForce` **une fois par corps**. Si `updateForce` faisait avancer le
temps, une explosion qui touche 10 corps vieillirait 10 fois plus vite
qu'une qui en touche 1.

Donc :
- `updateForce` **lit** l'âge mais ne le modifie **jamais** ;
- le jeu appelle `advanceTime(dt)` **une fois par pas**, après la physique ;
- `resetTime()` remet à 0, `elapsedTime()` lit l'âge.

Le test EX11 le vérifie : avec 2 ou avec 10 corps, même force et même âge.

### 9.8 Réglages invalides

Règle choisie (l'énoncé demande de la documenter) : **un réglage invalide
désactive sa phase**, au lieu de planter ou de produire NaN. Par exemple :
- durée ou force à 0 (ou négative) → phase désactivée ;
- onde de choc avec une vitesse ou une épaisseur nulle → désactivée ;
- convection avec un rayon ou une hauteur nuls → désactivée ;
- `r_min > r_max` → implosion désactivée.

Une implosion désactivée dure 0 s : l'onde de choc démarre tout de suite.

### 9.9 Le registre de forces et la durée de vie

| Fonction | Ce qu'elle fait |
|---|---|
| `remove(corps, générateur)` | retire **toutes** les copies de CE couple, et seulement lui (EX12) |
| `removeBody(corps)` | retire tout ce qui concerne un corps (avant de le détruire) |
| `removeGenerator(générateur)` | retire tout ce qui concerne une explosion (avant de la détruire) |
| `clear()` | oublie tous les liens **sans rien détruire** (EX13) |

**La règle d'or** : on retire un corps ou une explosion du registre
**avant** de le détruire. Sinon, au prochain `updateForces`, le registre
utiliserait un pointeur vers un objet qui n'existe plus : plantage ou
comportement imprévisible. Le test EX14 détruit un corps en plein souffle,
continue 30 pas, et recommence comme après un reset.

### 9.10 L'ordre d'un pas avec une explosion (énoncé, étape H)

1. appliquer les forces du registre (une fois) ;
2. intégrer chaque corps (une fois) ;
3. détecter et résoudre les collisions ;
4. publier les événements, puis faire les suppressions différées ;
5. **avancer l'horloge de chaque explosion (une fois)** ;
6. si une explosion est terminée : la retirer du registre, puis la
   détruire.

### 9.11 Les tests (EX01 à EX14)

Chaque test crée un corps sans gravité ni amortissement, applique
l'explosion, fait **un** `integrate()` de 1/60 s, puis **déduit la force**
du changement de vitesse : `F = masse × Δv / dt`. On mesure donc ce que
Cyclone a réellement fait, pas une valeur interne.

| Test | Ce qu'il vérifie |
|---|---|
| EX01 | constructible, valeurs par défaut valides, horloges indépendantes |
| EX02, EX03 | implosion : direction, bornes de rayon et de temps, centre |
| EX04 à EX06 | onde : déplacement, profil en 5 zones, affaiblissement |
| EX07 | effet de la vitesse du corps (fuite, retour, côté) |
| EX08, EX09 | convection : cylindre, affaiblissement, superposition |
| EX10 | même force, masse double → vitesse moitié ; corps fixe immobile |
| EX11 | une seule horloge, quel que soit le nombre de corps |
| EX12, EX13 | `remove` et `clear` du registre |
| EX14 | suppression d'un corps en plein souffle, sans pointeur fantôme |

### 9.12 Ce qui reste (après la fusion avec S1)

**Le projectile explosif (étape J)** et le test **EX15** : il faut le
lanceur, les projectiles, la cage et la physique de la branche S1. Idée :
- un 3e type de projectile (`ExplosiveProjectile`) ;
- au premier **vrai** choc (événement `Enter` assez fort), on crée UNE
  explosion à l'endroit du choc et on l'enregistre avec les corps
  dynamiques ;
- la cage n'est cassée **que** par ses règles de dégâts habituelles (un
  bloc projeté qui la percute), jamais par un test de distance ;
- au reset : retirer et détruire les explosions en cours, vider le
  registre.

### 9.13 Questions probables à l'oral

**« Pourquoi l'horloge n'avance-t-elle pas dans updateForce ? »**
Parce que `updateForce` est appelée une fois par corps : l'explosion
vieillirait plus vite quand elle touche plus d'objets. L'âge est avancé une
fois par pas, par le jeu.

**« Pourquoi des rampes dans le profil de l'onde ? »**
Pour éviter un saut brutal de force quand l'onde arrive sur un objet, et
pour qu'un objet ne soit pas « raté » entre deux pas.

**« Que se passe-t-il au centre exact de l'explosion ? »**
Pas de force radiale (pas de direction définie, et on évite une division
par zéro). La convection, elle, agit quand même car elle pousse toujours
vers le haut.

**« Comment testez-vous une force ? »**
On ne lit pas une valeur interne : on fait un vrai pas de Cyclone et on
déduit la force du changement de vitesse (`F = m Δv / dt`).

**« Comment évitez-vous les pointeurs fantômes ? »**
On retire toujours du registre avant de détruire (`removeBody`,
`removeGenerator`), et `clear()` au reset.

---

## 10. Réintégration de la branche S1 (lanceur, trajectoire, entrées)

### 10.1 Ce qui s'était passé

1. S1 a été fusionnée dans `Princip_dev`, mais la fusion cassait la
   compilation.
2. La fusion a été annulée par un **revert** (PR #3).
3. Problème : un revert retire le code, mais git **se souvient** que S1 a
   déjà été fusionnée. Refusionner S1 ne fait donc **plus rien** (« 0
   fichier modifié »).

**Solution** : « annuler l'annulation » (`git revert` du commit de revert),
ce qui remet exactement le code de S1. Puis résoudre les conflits et
assembler son code avec le reste.

### 10.2 Pourquoi Visual Studio « cherchait des fichiers »

Les fichiers de projet (`.slnx`, `.vcxproj`) sont **générés** par
`build-VisualStudio2026.bat` avec la liste des fichiers présents à ce
moment-là. Après un changement de branche, des fichiers disparaissent
mais la liste reste l'ancienne.

**Règle** : après chaque changement de branche, fusion ou `pull`, fermer
Visual Studio et relancer `build-VisualStudio2026.bat`.

### 10.3 Ce qui a été assemblé

| Élément de S1 | Décision | Pourquoi |
|---|---|---|
| `Launcher`, `ShotSettings`, `TrajectoryPredictor`, `InputController` | gardés tels quels | ils fonctionnent et sont testés |
| `launcher_test.cpp` | déplacé dans `tests/` | à la racine, il n'était jamais compilé |
| `GameController.h` (classe vide) | supprimé | doublon de notre `game_controller.h` |
| `SiegeLab_Library.vcxproj` fait à la main | supprimé | c'est premake qui génère les projets |
| `main.cpp` (tout le code de S1 dedans) | notre version gardée | son code a été déplacé dans `GameController` |
| `input_snapshot.h` (deux versions) | fusionnées | son tableau `keys[]` + nos champs `..._pressed` |

### 10.4 Comment son code est branché dans GameController

- **Entrées** : `ProcessInput()` lit nos touches (tableau `kKeyBindings`),
  puis recopie les touches du lanceur depuis `InputController::capture()`
  (son tableau `raylibKeys`). Le clic sur l'oiseau et les gestes
  (TAP / HOLD / DRAG) sont aussi appelés ici.
- **Visée** : à chaque pas fixe, **seulement en partie et quand aucun tir
  ne vole**, `Launcher::aim()` puis `TrajectoryPredictor::Predict()` pour
  la courbe rouge.
- **Tir (temporaire)** : en attendant le vrai projectile Cyclone, le tir
  **suit la courbe prévue**, un point par pas. La caméra FPS suit cette
  balle. Quand la courbe touche le sol, `projectile_in_flight` repasse à
  `false`, ce qui permet à la machine à états de détecter la défaite.
- **Reset** : le lanceur revient à 0° / 45° / 20 m/s, projectile standard.

### 10.5 Touches finales du jeu

| Touche | Action |
|---|---|
| Entrée | jouer |
| A / D | viser à gauche / à droite (Q / D sur clavier AZERTY) |
| W / S | viser plus haut / plus bas (Z / S sur clavier AZERTY) |
| Q / E | moins / plus de puissance (A / E sur clavier AZERTY) |
| 1 / 2 | projectile standard / lourd |
| Espace | tirer |
| C | caméra suivante |
| R | menu / recommencer |
| K | TEMPORAIRE : simuler la cage cassée |
| clic droit + souris, molette | caméra orbitale |
| flèches, Page haut / Page bas | caméra libre |

### 10.6 À dire au binôme

- **Ne plus fusionner S1** : son code est maintenant dans `Princip_dev`.
  Repartir de `Princip_dev` à jour (`git pull`) et créer une nouvelle
  branche pour la suite (projectiles, physique).
- **Relancer le `.bat`** après chaque `pull`.
- Ses fichiers gardent son style (tabulations, `#pragma once`,
  `camelCase`, pas de namespace) : à aligner sur les conventions du cours
  quand il aura le temps. Il reste aussi 2 avertissements dans
  `Launcher.cpp` (conversion `double` → `float` sur `R_PI`).
