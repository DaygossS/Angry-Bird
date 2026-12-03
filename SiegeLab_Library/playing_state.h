#ifndef SIEGE_LAB_PLAYING_STATE_H_
#define SIEGE_LAB_PLAYING_STATE_H_

#include "game_context.h"
#include "i_game_state.h"
#include "input_snapshot.h"

namespace siege_lab
{
class AudioFeedback;

class PlayingState : public IGameState
{
 public:
  explicit PlayingState(AudioFeedback* _audio = nullptr);

  GameStateId GetId() const override;
  void OnEnter(GameContext& _context) override;
  void OnExit(GameContext& _context) override;
  GameStateId Update(GameContext& _context, const InputSnapshot& _input,
                     float _dt) override;

 private:
  void HandleFire(GameContext& _context, const InputSnapshot& _input) const;
  bool HandleCageDestroyed(GameContext& _context) const;
  bool HandleLoseCheck(GameContext& _context, float _dt) const;

  AudioFeedback* m_audio;
};

}  // namespace siege_lab

#endif  // SIEGE_LAB_PLAYING_STATE_H_
