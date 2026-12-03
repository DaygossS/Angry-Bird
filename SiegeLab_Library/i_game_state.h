#ifndef SIEGE_LAB_I_GAME_STATE_H_
#define SIEGE_LAB_I_GAME_STATE_H_

#include "game_context.h"
#include "input_snapshot.h"

namespace siege_lab
{
enum class GameStateId
{
  kStart,
  kPlaying,
  kGameOver
};
inline constexpr int kGameStateCount = 3;

class IGameState
{
 public:
  virtual ~IGameState() = default;

  virtual GameStateId GetId() const = 0;

  virtual void OnEnter(GameContext& _context) = 0;
  virtual void OnExit(GameContext& _context) = 0;

  virtual GameStateId Update(GameContext& _context,
                             const InputSnapshot& _input, float _dt) = 0;
};

}  // namespace siege_lab

#endif  // SIEGE_LAB_I_GAME_STATE_H_
