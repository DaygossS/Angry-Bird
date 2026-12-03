#include <gtest/gtest.h>

#include "game_context.h"
#include "game_state_test_helpers.h"
#include "i_game_state.h"

namespace siege_lab
{
namespace
{
using test::GameFixture;
using test::NoInput;
using test::PressEnter;
using test::PressR;

TEST(GameState, RestartResetsEverything)
{
  // Prepare : une partie gagnée (score 100, plus de cage)
  GameFixture game;
  game.machine.Start(game.context);
  game.Step(PressEnter());
  game.context.pending_cage_destructions = 1;
  game.Step(NoInput());
  ASSERT_EQ(game.machine.GetCurrentId(), GameStateId::kGameOver);
  game.context.reset_requested = false;

  // Run + Check : R -> retour à Start, tout est remis à zéro
  game.Step(PressR());
  EXPECT_EQ(game.machine.GetCurrentId(), GameStateId::kStart);
  EXPECT_EQ(game.context.score, 0);
  EXPECT_EQ(game.context.rounds_left, 3);
  EXPECT_EQ(game.context.cages_left, 1);
  EXPECT_EQ(game.context.result, GameResult::kNone);
  EXPECT_TRUE(game.context.reset_requested);

  // Run + Check : Entrée relance une nouvelle partie
  game.Step(PressEnter());
  EXPECT_EQ(game.machine.GetCurrentId(), GameStateId::kPlaying);
}

TEST(GameState, RestartFromPlayingGoesBackToStart)
{
  // Prepare
  GameFixture game;
  game.machine.Start(game.context);
  game.Step(PressEnter());
  ASSERT_EQ(game.machine.GetCurrentId(), GameStateId::kPlaying);

  // Run
  game.Step(PressR());

  // Check
  EXPECT_EQ(game.machine.GetCurrentId(), GameStateId::kStart);
}

}  // namespace
}  // namespace siege_lab
