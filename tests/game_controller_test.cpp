#include <gtest/gtest.h>

#include "game_controller.h"
#include "i_game_state.h"

namespace siege_lab
{
namespace
{
TEST(GameController, ConstructorStartsInStartState)
{
  // Prepare + Run
  const GameController game;

  // Check
  EXPECT_EQ(game.GetStateId(), GameStateId::kStart);
  EXPECT_TRUE(game.GetContext().reset_requested);
}

TEST(GameController, CageDestroyedEventIsQueued)
{
  // Prepare
  GameController game;

  // Run
  game.OnCageDestroyed();

  // Check : l'événement attend que PlayingState le traite au prochain pas
  EXPECT_EQ(game.GetContext().pending_cage_destructions, 1);
}

}  // namespace
}  // namespace siege_lab
