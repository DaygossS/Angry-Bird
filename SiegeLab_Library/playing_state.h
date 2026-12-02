#ifndef SIEGE_LAB_PLAYING_STATE_H_
#define SIEGE_LAB_PLAYING_STATE_H_

#include "game_context.h"
#include "i_game_state.h"
#include "input_snapshot.h"

namespace siege_lab
{

class AudioFeedback;  // déclaration anticipée : un pointeur suffit ici

// État « partie en cours » (énoncé M10, tests GS02, GS03, GS05, GS09).
// À chaque pas, dans cet ordre :
//   1. R           -> retour à Start ;
//   2. Espace      -> un tir, s'il reste des projectiles ;
//   3. cage cassée -> victoire ;
//   4. plus de projectiles + tout est calme (ou trop long) -> défaite.
// Chaque point a sa petite fonction privée (règle des 25 lignes).
class PlayingState : public IGameState
{
 public:
  // _audio peut être nullptr (dans les tests M10 : pas de son).
  explicit PlayingState(AudioFeedback* _audio = nullptr);

  GameStateId GetId() const override;
  void OnEnter(GameContext& _context) override;
  void OnExit(GameContext& _context) override;
  GameStateId Update(GameContext& _context, const InputSnapshot& _input,
                     float _dt) override;

 private:
  // 2. Tire si Espace vient d'être appuyé et qu'il reste des projectiles.
  void HandleFire(GameContext& _context, const InputSnapshot& _input) const;
  // 3. Traite les « cage détruite » reçus. true si plus aucune cage.
  bool HandleCageDestroyed(GameContext& _context) const;
  // 4. Avance les minuteries de défaite. true si la partie est perdue.
  bool HandleLoseCheck(GameContext& _context, float _dt) const;

  AudioFeedback* m_audio;  // ne le possède pas : appartient au Controller
};

}  // namespace siege_lab

#endif  // SIEGE_LAB_PLAYING_STATE_H_
