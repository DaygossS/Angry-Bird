#ifndef SIEGE_LAB_GAME_STATE_MACHINE_H_
#define SIEGE_LAB_GAME_STATE_MACHINE_H_

#include <array>

#include "game_context.h"
#include "i_game_state.h"
#include "input_snapshot.h"

namespace siege_lab
{
class GameStateMachine
{
 public:
  GameStateMachine(IGameState* _start, IGameState* _playing,
                   IGameState* _game_over);

  void Start(GameContext& _context);

  void TransitionTo(GameStateId _next, GameContext& _context);

  void Update(GameContext& _context, const InputSnapshot& _input,
              float _dt);

  GameStateId GetCurrentId() const;

 private:
  IGameState* GetState(GameStateId _id) const;

  std::array<IGameState*, kGameStateCount> m_states{};
  GameStateId m_current = GameStateId::kStart;
  bool m_is_started = false;
  bool m_is_transitioning = false;
};

}  // namespace siege_lab

#endif  // SIEGE_LAB_GAME_STATE_MACHINE_H_
