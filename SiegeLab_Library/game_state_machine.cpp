#include "pch.h"
#include "game_state_machine.h"

namespace siege_lab
{

GameStateMachine::GameStateMachine(IGameState* _start,
                                   IGameState* _playing,
                                   IGameState* _game_over)
    : m_states{_start, _playing, _game_over}
{
  // Les états sont rangés dans l'ORDRE de l'enum GameStateId :
  // index 0 = kStart, 1 = kPlaying, 2 = kGameOver.
}

void GameStateMachine::Start(GameContext& _context)
{
  // Un 2e appel ne doit pas rappeler Start.OnEnter() (GS07).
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
  // GS08 : aller vers l'état où l'on est déjà ne fait rien.
  // Réentrance : si un OnEnter/OnExit redemandait une transition pendant
  // qu'on est en train d'en faire une, on l'ignore pour ne jamais mélanger
  // l'ordre des appels.
  if (_next == m_current || m_is_transitioning)
  {
    return;
  }
  m_is_transitioning = true;
  GetState(m_current)->OnExit(_context);   // on quitte l'ancien...
  m_current = _next;
  GetState(m_current)->OnEnter(_context);  // ...puis on entre dans le neuf
  m_is_transitioning = false;
}

void GameStateMachine::Update(GameContext& _context,
                              const InputSnapshot& _input, float _dt)
{
  // L'état actuel fait son travail et DIT où aller ; la machine décide.
  const GameStateId next = GetState(m_current)->Update(_context, _input, _dt);
  TransitionTo(next, _context);
}

GameStateId GameStateMachine::GetCurrentId() const
{
  return m_current;
}

IGameState* GameStateMachine::GetState(GameStateId _id) const
{
  // Une enum class ne se convertit pas toute seule en nombre :
  // static_cast. kStart vaut 0, kPlaying 1, kGameOver 2.
  return m_states[static_cast<std::size_t>(_id)];
}

}  // namespace siege_lab
