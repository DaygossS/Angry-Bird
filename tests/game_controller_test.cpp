// Tests du GameController SANS fenêtre (on n'appelle jamais Run(),
// ProcessInput() ni Draw(), qui ont besoin de raylib).

#include <gtest/gtest.h>

#include "game_controller.h"
#include "i_game_state.h"

namespace siege_lab
{
namespace
{

// Le constructeur doit démarrer la machine : StartState::OnEnter() a donc
// déjà demandé une reconstruction de la scène.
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

// =========================================================================
// À ÉCRIRE PLUS TARD (quand SceneObjects, la cage et le DamageSystem de
// ton binôme seront fusionnés) :
//
// GS04 (partie objets) · TEST(GameState, RestartResetsEverything)
//   Après R : les anciens EntityId ne sont plus valides (pool.Get -> null),
//   anciennes paires de collision et abonnements supprimés.
//
// GS06 · TEST(GameState, RestartRestoresSingleListenerSubscription)
//   1 DamageSystem abonné, 1 cage ; faire 3 Restart() ; publier UN
//   événement Enter à 4 m/s sur la cage actuelle.
//   Attendu : exactement 1 appel au listener actuel, 1 cage détruite,
//   0 appel aux anciens listeners, 0 abonnement en double.
//   Piège classique : s'abonner dans Restart() SANS s'être désabonné
//   avant -> après 3 resets, 4 abonnements -> 4 appels au lieu de 1.
// =========================================================================

}  // namespace
}  // namespace siege_lab
