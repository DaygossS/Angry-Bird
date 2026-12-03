#ifndef SIEGE_LAB_AUDIO_FEEDBACK_H_
#define SIEGE_LAB_AUDIO_FEEDBACK_H_

#include "collision_event.h"
#include "game_context.h"
#include "sound_bank.h"

namespace siege_lab
{
inline constexpr float kImpactSoundMinSpeed = 2.0f;

class AudioFeedback : public ICollisionListener
{
 public:
  explicit AudioFeedback(IAudioSink* _sink);

  void OnCollision(const CollisionEvent& _event) override;
  void OnShot();
  void OnCageBroken();
  void OnGameOver(GameResult _result);
  void Reset();

 private:
  void Play(SoundId _id);

  IAudioSink* m_sink;
  bool m_cage_break_played = false;
};

}  // namespace siege_lab

#endif  // SIEGE_LAB_AUDIO_FEEDBACK_H_
