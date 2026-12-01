// Tests de la machine à états seule (énoncé GS07, GS08).
// On utilise de FAUX états « espions » qui notent chaque appel dans un
// journal : on vérifie ainsi l'ORDRE et le NOMBRE des OnEnter/OnExit.

#include <gtest/gtest.h>

#include <string>
#include <vector>

#include "game_context.h"
#include "game_state_machine.h"
#include "i_game_state.h"
#include "input_snapshot.h"

namespace siege_lab
{
namespace
{

class SpyState : public IGameState
{
 public:
  SpyState(GameStateId _id, const std::string& _name,
           std::vector<std::string>* _log)
      : m_id(_id), m_name(_name), m_log(_log), m_next(_id)
  {
  }

  GameStateId GetId() const override { return m_id; }
  void OnEnter(GameContext&) override
  {
    m_log->push_back(m_name + ".enter");
    ++m_enter_count;
  }
  void OnExit(GameContext&) override
  {
    m_log->push_back(m_name + ".exit");
    ++m_exit_count;
  }
  // L'espion renvoie l'état que le test lui a demandé avec SetNext().
  GameStateId Update(GameContext&, const InputSnapshot&, float) override
  {
    return m_next;
  }

  void SetNext(GameStateId _next) { m_next = _next; }
  void ResetCounters()
  {
    m_enter_count = 0;
    m_exit_count = 0;
  }
  int GetEnterCount() const { return m_enter_count; }
  int GetExitCount() const { return m_exit_count; }

 private:
  GameStateId m_id;
  std::string m_name;
  std::vector<std::string>* m_log;
  GameStateId m_next;
  int m_enter_count = 0;
  int m_exit_count = 0;
};

TEST(GameState, EnterExitCalledExactlyOnceInOrder)
{
  // Prepare
  std::vector<std::string> log;
  SpyState start(GameStateId::kStart, "Start", &log);
  SpyState playing(GameStateId::kPlaying, "Playing", &log);
  SpyState game_over(GameStateId::kGameOver, "GameOver", &log);
  GameStateMachine machine(&start, &playing, &game_over);
  GameContext context;

  // Run : démarrage (2 fois : le 2e ne doit rien faire), Entrée, victoire,
  // puis R
  machine.Start(context);
  machine.Start(context);
  start.SetNext(GameStateId::kPlaying);
  machine.Update(context, InputSnapshot{}, 1.0f / 60.0f);
  playing.SetNext(GameStateId::kGameOver);
  machine.Update(context, InputSnapshot{}, 1.0f / 60.0f);
  game_over.SetNext(GameStateId::kStart);
  machine.Update(context, InputSnapshot{}, 1.0f / 60.0f);

  // Check : exactement cette liste, dans cet ordre, rien de plus
  const std::vector<std::string> expected = {
      "Start.enter",    "Start.exit",    "Playing.enter", "Playing.exit",
      "GameOver.enter", "GameOver.exit", "Start.enter"};
  EXPECT_EQ(log, expected);
  EXPECT_EQ(machine.GetCurrentId(), GameStateId::kStart);
}

TEST(GameState, NoOpTransitionHasNoLifecycleCallbacks)
{
  // Prepare : la machine est déjà dans Playing
  std::vector<std::string> log;
  SpyState start(GameStateId::kStart, "Start", &log);
  SpyState playing(GameStateId::kPlaying, "Playing", &log);
  SpyState game_over(GameStateId::kGameOver, "GameOver", &log);
  GameStateMachine machine(&start, &playing, &game_over);
  GameContext context;
  machine.Start(context);
  start.SetNext(GameStateId::kPlaying);
  machine.Update(context, InputSnapshot{}, 1.0f / 60.0f);
  start.ResetCounters();
  playing.ResetCounters();
  game_over.ResetCounters();

  // Run : 3 transitions vers l'état actuel, puis 120 pas
  for (int attempt = 0; attempt < 3; ++attempt)
  {
    machine.TransitionTo(GameStateId::kPlaying, context);
  }
  for (int frame = 0; frame < 120; ++frame)
  {
    machine.Update(context, InputSnapshot{}, 1.0f / 60.0f);
  }

  // Check : aucun OnEnter / OnExit, et toujours dans Playing
  EXPECT_EQ(playing.GetEnterCount(), 0);
  EXPECT_EQ(playing.GetExitCount(), 0);
  EXPECT_EQ(start.GetEnterCount(), 0);
  EXPECT_EQ(game_over.GetEnterCount(), 0);
  EXPECT_EQ(machine.GetCurrentId(), GameStateId::kPlaying);
}

}  // namespace
}  // namespace siege_lab
