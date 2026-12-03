#include "pch.h"
#include "audio_feedback.h"

namespace siege_lab
{
AudioFeedback::AudioFeedback(IAudioSink* _sink) : m_sink(_sink)
{
}

void AudioFeedback::OnCollision(const CollisionEvent& _event)
{
  if (_event.phase == CollisionPhase::kEnter
      && _event.impact_speed >= kImpactSoundMinSpeed)
  {
    Play(SoundId::kImpact);
  }
}

void AudioFeedback::OnShot()
{
  Play(SoundId::kShot);
}

void AudioFeedback::OnCageBroken()
{
  if (m_cage_break_played)
  {
    return;
  }
  m_cage_break_played = true;
  Play(SoundId::kCageBreak);
}

void AudioFeedback::OnGameOver(GameResult _result)
{
  if (_result == GameResult::kWin)
  {
    Play(SoundId::kWin);
  }
  else if (_result == GameResult::kLose)
  {
    Play(SoundId::kLose);
  }
}

void AudioFeedback::Reset()
{
  m_cage_break_played = false;
}

void AudioFeedback::Play(SoundId _id)
{
  if (m_sink != nullptr)
  {
    m_sink->Play(_id);
  }
}

}  // namespace siege_lab
