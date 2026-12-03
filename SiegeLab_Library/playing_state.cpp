#include "pch.h"
#include "playing_state.h"

#include "audio_feedback.h"

namespace siege_lab
{
PlayingState::PlayingState(AudioFeedback* _audio) : m_audio(_audio)
{
}

GameStateId PlayingState::GetId() const
{
  return GameStateId::kPlaying;
}

void PlayingState::OnEnter(GameContext& _context)
{
  _context.rest_time = 0.0f;
  _context.settling_time = 0.0f;
}

void PlayingState::OnExit(GameContext& _context)
{
}

GameStateId PlayingState::Update(GameContext& _context,
                                 const InputSnapshot& _input, float _dt)
{
  if (_input.restart_pressed)
  {
    return GameStateId::kStart;
  }
  HandleFire(_context, _input);
  // Victoire testée avant la défaite
  if (HandleCageDestroyed(_context))
  {
    _context.result = GameResult::kWin;
    return GameStateId::kGameOver;
  }
  if (HandleLoseCheck(_context, _dt))
  {
    _context.result = GameResult::kLose;
    return GameStateId::kGameOver;
  }
  return GetId();
}

void PlayingState::HandleFire(GameContext& _context,
                              const InputSnapshot& _input) const
{
  if (!_input.fire_pressed || _context.rounds_left <= 0
      || _context.projectile_in_flight)
  {
    return;
  }
  --_context.rounds_left;
  ++_context.shots_fired;
  _context.fire_requested = true;
  _context.projectile_in_flight = true;
  if (m_audio != nullptr)
  {
    m_audio->OnShot();
  }
}

bool PlayingState::HandleCageDestroyed(GameContext& _context) const
{
  bool received_event = false;
  while (_context.pending_cage_destructions > 0)
  {
    --_context.pending_cage_destructions;
    received_event = true;
    // Un doublon pour une cage déjà comptée ne rapporte rien
    if (_context.cages_left > 0)
    {
      --_context.cages_left;
      _context.score += kCageScore;
    }
  }
  return received_event && _context.cages_left == 0;
}

bool PlayingState::HandleLoseCheck(GameContext& _context, float _dt) const
{
  if (_context.rounds_left > 0 || _context.projectile_in_flight)
  {
    _context.rest_time = 0.0f;
    _context.settling_time = 0.0f;
    return false;
  }
  _context.settling_time += _dt;
  _context.rest_time = _context.world_is_quiet ? _context.rest_time + _dt
                                               : 0.0f;
  // Défaite après 1 s de calme continu, ou 5 s d'attente maximum
  return _context.rest_time >= kMinRestTime
         || _context.settling_time >= kSettlingTimeout;
}

}  // namespace siege_lab
