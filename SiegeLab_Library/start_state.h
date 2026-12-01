#ifndef SIEGE_LAB_START_STATE_H_
#define SIEGE_LAB_START_STATE_H_

#include "game_context.h"
#include "i_game_state.h"
#include "input_snapshot.h"

namespace siege_lab
{

// État « écran de départ » (énoncé M10, tests GS01, GS04).
// - En entrant : remet TOUTE la partie à zéro (score, projectiles, cage)
//   et demande au GameController de reconstruire la scène.
// - Attend la touche Entrée pour lancer la partie. Espace ne tire pas.
class StartState : public IGameState
{
 public:
  GameStateId GetId() const override;
  void OnEnter(GameContext& _context) override;
  void OnExit(GameContext& _context) override;
  GameStateId Update(GameContext& _context, const InputSnapshot& _input,
                     float _dt) override;
};

}  // namespace siege_lab

#endif  // SIEGE_LAB_START_STATE_H_
