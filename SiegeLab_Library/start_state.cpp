#include "pch.h"
#include "start_state.h"

namespace siege_lab
{

GameStateId StartState::GetId() const
{
  return GameStateId::kStart;
}

void StartState::OnEnter(GameContext& _context)
{
  // Nouvelle partie : on remplace tout le contexte par un contexte neuf,
  // avec les valeurs par défaut de game_context.h (3 projectiles, 1 cage,
  // score 0, aucun résultat...).
  _context = GameContext{};
  // PUIS on demande au GameController de reconstruire la scène. Dans cet
  // ordre : écrit avant, ce drapeau aurait été effacé par la ligne du
  // dessus.
  _context.reset_requested = true;
}

void StartState::OnExit(GameContext& _context)
{
  // Rien à faire en quittant l'écran de départ.
}

GameStateId StartState::Update(GameContext& _context,
                               const InputSnapshot& _input, float _dt)
{
  // Seule Entrée fait quelque chose ici. Espace est volontairement
  // ignorée : on ne tire pas depuis le menu (GS01).
  if (_input.start_pressed)
  {
    return GameStateId::kPlaying;
  }
  return GetId();
}

}  // namespace siege_lab
