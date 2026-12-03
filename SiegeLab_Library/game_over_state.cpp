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
  // Son joué ici car OnEnter n'est appelé qu'une fois
  if (m_audio != nullptr)
  {
    m_audio->OnGameOver(_context.result);
  }
}

void GameOverState::OnExit(GameContext& _context)
{
}

GameStateId GameOverState::Update(GameContext& _context,
                                  const InputSnapshot& _input, float _dt)
{
  if (_input.restart_pressed)
  {
    return GameStateId::kStart;
  }
  return GetId();
}

}  // namespace siege_lab
