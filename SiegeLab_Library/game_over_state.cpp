#include "pch.h"
#include "game_over_state.h"

#include "audio_feedback.h"

namespace siege_lab
{

GameOverState::GameOverState(AudioFeedback* _audio) : m_audio(_audio)
{
}

GameStateId GameOverState::GetId() const
{
  return GameStateId::kGameOver;
}

void GameOverState::OnEnter(GameContext& _context)
{
  // Le son de victoire / défaite est demandé ICI et nulle part ailleurs :
  // OnEnter() n'est appelée qu'UNE fois par entrée dans l'état, donc le
  // son ne se répète pas pendant les Update() suivants (AU03).
  if (m_audio != nullptr)
  {
    m_audio->OnGameOver(_context.result);
  }
}

void GameOverState::OnExit(GameContext& _context)
{
  // Rien à faire.
}

GameStateId GameOverState::Update(GameContext& _context,
                                  const InputSnapshot& _input, float _dt)
{
  // Seule R fait quelque chose : retour au menu, qui remettra tout à
  // zéro. Espace est ignorée : on ne tire plus une fois la partie finie
  // (GS05).
  if (_input.restart_pressed)
  {
    return GameStateId::kStart;
  }
  return GetId();
}

}  // namespace siege_lab
