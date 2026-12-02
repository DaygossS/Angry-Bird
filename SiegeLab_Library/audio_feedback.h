#ifndef SIEGE_LAB_AUDIO_FEEDBACK_H_
#define SIEGE_LAB_AUDIO_FEEDBACK_H_

#include "collision_event.h"
#include "game_context.h"
#include "sound_bank.h"

namespace siege_lab
{

// En dessous de cette vitesse de choc, pas de son d'impact : on n'entend
// que les vrais coups, pas les petits frottements.
inline constexpr float kImpactSoundMinSpeed = 2.0f;  // m/s

// =========================================================================
// AudioFeedback — décide QUAND jouer quel son (énoncé M11, AU01 à AU03)
// =========================================================================
// Elle ne joue rien elle-même : elle envoie des ordres à un IAudioSink.
// - dans le jeu : la SoundBank (vrais sons) ;
// - dans les tests : une fausse qui compte les ordres.
// Toutes les règles « un seul son » sont ICI, au même endroit.
class AudioFeedback : public ICollisionListener
{
 public:
  explicit AudioFeedback(IAudioSink* _sink);

  // Choc entre deux objets : son d'impact seulement pour un vrai choc
  // (phase Enter ET vitesse suffisante).
  void OnCollision(const CollisionEvent& _event) override;
  // Un tir accepté (appelée par PlayingState : 1 tir = 1 son, AU01).
  void OnShot();
  // La cage casse : le son ne se joue qu'UNE fois par partie (AU02).
  void OnCageBroken();
  // Fin de partie (appelée par GameOverState::OnEnter, AU03).
  void OnGameOver(GameResult _result);
  // Nouvelle partie : la cage pourra de nouveau faire son bruit.
  void Reset();

 private:
  void Play(SoundId _id);

  IAudioSink* m_sink;  // ne la possède pas
  bool m_cage_break_played = false;
};

}  // namespace siege_lab

#endif  // SIEGE_LAB_AUDIO_FEEDBACK_H_
