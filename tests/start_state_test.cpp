// Test GS01 de l'énoncé : de l'écran de départ à la partie.

#include <gtest/gtest.h>

#include "game_state_test_helpers.h"
#include "i_game_state.h"

namespace siege_lab
{
namespace
{

using test::GameFixture;
using test::PressEnter;
using test::PressSpace;

TEST(GameState, StartToPlaying)
{
  // Prepare : la partie démarre dans Start
  GameFixture game;
  game.machine.Start(game.context);

  // Run + Check : Espace dans Start ne fait rien (aucun tir)
  game.Step(PressSpace());
  EXPECT_EQ(game.machine.GetCurrentId(), GameStateId::kStart);
  EXPECT_EQ(game.context.shots_fired, 0);

  // Run + Check : Entrée lance la partie avec 3 projectiles et 1 cage
  game.Step(PressEnter());
  EXPECT_EQ(game.machine.GetCurrentId(), GameStateId::kPlaying);
  EXPECT_EQ(game.context.rounds_left, 3);
  EXPECT_EQ(game.context.cages_left, 1);
}

// Test bonus : entrer dans Start demande de reconstruire la scène.
TEST(GameState, StartEnterRequestsSceneReset)
{
  // Prepare : un contexte « sale », comme après une partie
  GameFixture game;
  game.context.score = 250;
  game.context.rounds_left = 0;

  // Run
  game.machine.Start(game.context);

  // Check : tout est remis à zéro ET la scène doit être reconstruite
  EXPECT_EQ(game.context.score, 0);
  EXPECT_EQ(game.context.rounds_left, 3);
  EXPECT_TRUE(game.context.reset_requested);
}

}  // namespace
}  // namespace siege_lab
