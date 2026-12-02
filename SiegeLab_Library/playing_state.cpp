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
  // Les minuteries de défaite repartent de zéro à chaque partie.
  _context.rest_time = 0.0f;
  _context.settling_time = 0.0f;
}

void PlayingState::OnExit(GameContext& _context)
{
  // Rien à faire.
}

GameStateId PlayingState::Update(GameContext& _context,
                                 const InputSnapshot& _input, float _dt)
{
  if (_input.restart_pressed)
  {
    return GameStateId::kStart;
  }
  HandleFire(_context, _input);
  // La victoire est testée AVANT la défaite : si la cage casse au moment
  // où le dernier projectile s'arrête, c'est une victoire.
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
  // fire_pressed n'est vrai qu'à la frame de l'APPUI : maintenir Espace
  // 10 frames ne donne qu'un seul tir (GS05, AU01).
  if (!_input.fire_pressed || _context.rounds_left <= 0)
  {
    return;
  }
  --_context.rounds_left;
  ++_context.shots_fired;
  // L'état ne crée pas le projectile lui-même (il ne connaît pas Cyclone) :
  // il le DEMANDE au GameController, qui s'en charge au même pas.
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
    // Protection contre les doublons : un 2e événement pour une cage déjà
    // comptée ne rapporte rien (GS02).
    if (_context.cages_left > 0)
    {
      --_context.cages_left;
      _context.score += kCageScore;
    }
  }
  // « received_event » évite de gagner tout de suite une partie qui
  // commencerait avec 0 cage.
  return received_event && _context.cages_left == 0;
}

bool PlayingState::HandleLoseCheck(GameContext& _context, float _dt) const
{
  // On ne peut perdre que s'il n'y a plus de munitions ET plus rien en vol.
  if (_context.rounds_left > 0 || _context.projectile_in_flight)
  {
    _context.rest_time = 0.0f;
    _context.settling_time = 0.0f;
    return false;
  }
  // Minuterie de sécurité : avance quoi qu'il arrive (GS09).
  _context.settling_time += _dt;
  // Minuterie de calme : il faut un calme CONTINU, donc elle repart à 0
  // dès que quelque chose bouge (GS03).
  _context.rest_time = _context.world_is_quiet ? _context.rest_time + _dt
                                               : 0.0f;
  return _context.rest_time >= kMinRestTime
         || _context.settling_time >= kSettlingTimeout;
}

}  // namespace siege_lab
