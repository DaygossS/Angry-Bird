#include "pch.h"
#include "start_state.h"

namespace siege_lab
{
GameStateId StartState::GetId() const
{
  return GameStateId::kStart;
}

void StartState::OnEnter(GameContext& _context)
{
  // Remise à zéro complète de la partie
  _context = GameContext{};
  _context.reset_requested = true;
}

void StartState::OnExit(GameContext& _context)
{
}

GameStateId StartState::Update(GameContext& _context,
                               const InputSnapshot& _input, float _dt)
{
  if (_input.start_pressed)
  {
    return GameStateId::kPlaying;
  }
  return GetId();
}

}  // namespace siege_lab
