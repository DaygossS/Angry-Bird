#ifndef SIEGE_LAB_GAME_OVER_STATE_H_
#define SIEGE_LAB_GAME_OVER_STATE_H_

#include "game_context.h"
#include "i_game_state.h"
#include "input_snapshot.h"

namespace siege_lab
{

// État « fin de partie » (énoncé M10 + M11, tests GS04, GS05, AU03).
// Victoire OU défaite : c'est le même état, le résultat est rangé dans
// _context.result (énoncé : « win/lose is data, not a 4th class »).
// - Espace ne tire plus (GS05).
// - R ramène à Start, qui remet tout à zéro (GS04).
// - M11 : le son de victoire/défaite se joue UNE fois, dans OnEnter()
//   (AU03), jamais dans Update() (sinon il se répéterait à chaque frame).
class GameOverState : public IGameState
{
 public:
  GameStateId GetId() const override;
  void OnEnter(GameContext& _context) override;
  void OnExit(GameContext& _context) override;
  GameStateId Update(GameContext& _context, const InputSnapshot& _input,
                     float _dt) override;
};

}  // namespace siege_lab

#endif  // SIEGE_LAB_GAME_OVER_STATE_H_
