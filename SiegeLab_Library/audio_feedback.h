#ifndef SIEGE_LAB_AUDIO_FEEDBACK_H_
#define SIEGE_LAB_AUDIO_FEEDBACK_H_

// =========================================================================
// INDICES — AudioFeedback (énoncé M11, tests AU01 à AU03)
// =========================================================================
//
// RÔLE : décider QUAND jouer un son. Elle ne joue rien elle-même : elle
// envoie des ordres à un IAudioSink (sound_bank.h). Comme ça, dans les
// tests, on lui donne une FakeAudioSink qui compte les ordres.
//
// CE QU'IL FAUT DÉCLARER :
//   - Hérite de ICollisionListener (l'interface de la partie physique de
//     ton binôme : PhysicsWorld / CollisionEventDispatcher, énoncé 02).
//   - Constructeur : AudioFeedback(IAudioSink* _sink)  (un pointeur, pas
//     une référence : conventions du cours).
//   - OnCollision(const CollisionEvent& _event) override :
//       son d'impact SEULEMENT si _event.phase == Enter ET que
//       _event.impactSpeed dépasse un seuil (constante, ex. 2 m/s).
//       Les objets posés au repos ne génèrent pas de Enter -> silence.
//   - OnShot()        : son de tir (AU01 : 1 tir = 1 son, même si Espace
//                       reste enfoncé 10 frames -> appelle-la quand
//                       fire_requested est traité dans FixedTick, pas à
//                       chaque frame où la touche est enfoncée).
//   - OnCageBroken()  : son de cage cassée, UNE seule fois (AU02).
//                       Un membre bool m_cage_break_played suffit ;
//                       pense à le remettre à false au Restart() !
//   - OnGameOver(GameResult _result) : kWin ou kLose.
//
// QUI APPELLE OnGameOver ? GameOverState::OnEnter() (AU03), et nulle part
// ailleurs : OnEnter n'est appelée qu'une fois par entrée dans l'état,
// donc le son ne se répète pas pendant les 120 Update() suivants.
// Problème : GameOverState ne connaît pas AudioFeedback... Deux pistes :
//   a) ajouter un pointeur AudioFeedback* dans GameContext ;
//   b) mettre un drapeau « game_over_sound_requested » dans GameContext,
//      que GameController lit dans FixedTick (comme fire_requested).
//   La (b) ressemble à ce que tu as déjà fait : plus simple.
// =========================================================================

#endif  // SIEGE_LAB_AUDIO_FEEDBACK_H_
