// Tests de la partie en cours (énoncé GS02, GS03, GS05, GS09).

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
using test::PressSpace;

// Démarre la machine et passe directement dans Playing.
void StartPlaying(GameFixture& _game)
{
  _game.machine.Start(_game.context);
  _game.Step(PressEnter());
}

TEST(GameState, WinShowsGameOver)
{
  // Prepare
  GameFixture game;
  StartPlaying(game);

  // Run + Check : un 1er « cage détruite » -> victoire
  game.context.pending_cage_destructions = 1;
  game.Step(NoInput());
  EXPECT_EQ(game.machine.GetCurrentId(), GameStateId::kGameOver);
  EXPECT_EQ(game.context.result, GameResult::kWin);
  EXPECT_EQ(game.context.cages_left, 0);
  EXPECT_EQ(game.context.score, kCageScore);

  // Run + Check : le doublon ne change rien (score compté une seule fois)
  game.context.pending_cage_destructions = 1;
  game.Step(NoInput());
  EXPECT_EQ(game.machine.GetCurrentId(), GameStateId::kGameOver);
  EXPECT_EQ(game.context.score, kCageScore);
}

// Test bonus : deux événements pour la même cage dans le même pas.
TEST(GameState, DuplicateCageEventInSameTickScoredOnce)
{
  // Prepare
  GameFixture game;
  StartPlaying(game);

  // Run
  game.context.pending_cage_destructions = 2;
  game.Step(NoInput());

  // Check
  EXPECT_EQ(game.context.result, GameResult::kWin);
  EXPECT_EQ(game.context.score, kCageScore);
  EXPECT_EQ(game.context.pending_cage_destructions, 0);
}

TEST(GameState, LoseWaitsForSettling)
{
  // Prepare : plus de projectile en réserve, le dernier vole encore
  GameFixture game;
  StartPlaying(game);
  game.context.rounds_left = 0;
  game.context.projectile_in_flight = true;

  // Run + Check : tant qu'il vole, on joue toujours (2 s)
  game.Step(NoInput(), 120);
  EXPECT_EQ(game.machine.GetCurrentId(), GameStateId::kPlaying);

  // Run + Check : il s'est arrêté, tout est calme depuis 0,5 s -> trop tôt
  game.context.projectile_in_flight = false;
  game.context.world_is_quiet = true;
  game.Step(NoInput(), 30);
  EXPECT_EQ(game.machine.GetCurrentId(), GameStateId::kPlaying);

  // Run + Check : calme depuis 1,5 s -> défaite
  game.Step(NoInput(), 60);
  EXPECT_EQ(game.machine.GetCurrentId(), GameStateId::kGameOver);
  EXPECT_EQ(game.context.result, GameResult::kLose);
}

TEST(GameState, PlayingOnlyAcceptsFire)
{
  // Prepare + Check : Espace dans Start -> aucun tir
  GameFixture game;
  game.machine.Start(game.context);
  game.Step(PressSpace());
  EXPECT_EQ(game.context.shots_fired, 0);

  // Run + Check : dans Playing, Espace appuyé puis MAINTENU 2 pas -> 1 tir
  game.Step(PressEnter());
  game.Step(PressSpace());
  game.Step(NoInput(), 2);
  EXPECT_EQ(game.context.shots_fired, 1);
  EXPECT_EQ(game.context.rounds_left, 2);
  EXPECT_TRUE(game.context.fire_requested);

  // Run + Check : dans GameOver, Espace ne tire plus
  game.context.pending_cage_destructions = 1;
  game.Step(NoInput());
  ASSERT_EQ(game.machine.GetCurrentId(), GameStateId::kGameOver);
  game.Step(PressSpace());
  EXPECT_EQ(game.context.shots_fired, 1);
  EXPECT_EQ(game.context.rounds_left, 2);
}

TEST(GameState, SettlingTimeoutPreventsSoftlock)
{
  // Prepare : plus de projectile, rien ne vole, mais une boîte tremble
  // sans fin : le monde n'est JAMAIS calme
  GameFixture game;
  StartPlaying(game);
  game.context.rounds_left = 0;
  game.context.projectile_in_flight = false;
  game.context.world_is_quiet = false;

  // Run : 300 pas de 1/60 s = 5 s
  game.Step(NoInput(), 300);

  // Check : la minuterie de sécurité a déclenché la défaite
  EXPECT_EQ(game.machine.GetCurrentId(), GameStateId::kGameOver);
  EXPECT_EQ(game.context.result, GameResult::kLose);
}

}  // namespace
}  // namespace siege_lab
