#ifndef SIEGE_LAB_GAME_CONTEXT_H_
#define SIEGE_LAB_GAME_CONTEXT_H_

namespace siege_lab
{
enum class GameResult
{
  kNone,
  kWin,
  kLose
};

inline constexpr int kStartingRounds = 3;
inline constexpr int kStartingCages = 1;
inline constexpr int kCageScore = 100;
inline constexpr float kMinRestTime = 1.0f;
inline constexpr float kSettlingTimeout = 5.0f;

struct GameContext
{
  int rounds_left = kStartingRounds;
  int cages_left = kStartingCages;
  int score = 0;
  int shots_fired = 0;
  GameResult result = GameResult::kNone;

  bool projectile_in_flight = false;
  bool world_is_quiet = true;
  int pending_cage_destructions = 0;

  bool fire_requested = false;
  bool reset_requested = false;

  float rest_time = 0.0f;
  float settling_time = 0.0f;
};

}  // namespace siege_lab

#endif  // SIEGE_LAB_GAME_CONTEXT_H_
