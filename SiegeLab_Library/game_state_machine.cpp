#include "pch.h"
#include "game_state_machine.h"

namespace siege_lab
{
GameStateMachine::GameStateMachine(IGameState* _start,
                                   IGameState* _playing,
                                   IGameState* _game_over)
    : m_states{_start, _playing, _game_over}
{
}

void GameStateMachine::Start(GameContext& _context)
{
  if (m_is_started)
  {
    return;
  }
  m_is_started = true;
  m_current = GameStateId::kStart;
  GetState(m_current)->OnEnter(_context);
}

void GameStateMachine::TransitionTo(GameStateId _next, GameContext& _context)
{
  // Ignore les transitions vers l'état actuel et la réentrance
  if (_next == m_current || m_is_transitioning)
  {
    return;
  }
  m_is_transitioning = true;
  GetState(m_current)->OnExit(_context);
  m_current = _next;
  GetState(m_current)->OnEnter(_context);
  m_is_transitioning = false;
}

void GameStateMachine::Update(GameContext& _context,
                              const InputSnapshot& _input, float _dt)
{
  const GameStateId next = GetState(m_current)->Update(_context, _input, _dt);
  TransitionTo(next, _context);
}

GameStateId GameStateMachine::GetCurrentId() const
{
  return m_current;
}

IGameState* GameStateMachine::GetState(GameStateId _id) const
{
  return m_states[static_cast<std::size_t>(_id)];
}

}  // namespace siege_lab
