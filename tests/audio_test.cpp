#include <gtest/gtest.h>

#include <array>

#include "audio_feedback.h"
#include "collision_event.h"
#include "game_context.h"
#include "game_over_state.h"
#include "game_state_machine.h"
#include "game_state_test_helpers.h"
#include "input_snapshot.h"
#include "playing_state.h"
#include "sound_bank.h"
#include "start_state.h"

namespace siege_lab
{
namespace
{
using test::kFixedDt;
using test::NoInput;
using test::PressEnter;
using test::PressSpace;

class FakeAudioSink : public IAudioSink
{
 public:
  void Play(SoundId _id) override
  {
    ++m_counts[static_cast<std::size_t>(_id)];
  }
  int GetCount(SoundId _id) const
  {
    return m_counts[static_cast<std::size_t>(_id)];
  }

 private:
  std::array<int, kSoundCount> m_counts{};
};

struct AudioGameFixture
{
  FakeAudioSink sink;
  AudioFeedback audio{&sink};
  StartState start;
  PlayingState playing{&audio};
  GameOverState game_over{&audio};
  GameStateMachine machine{&start, &playing, &game_over};
  GameContext context;

  void Step(const InputSnapshot& _input, int _count = 1)
  {
    for (int step = 0; step < _count; ++step)
    {
      machine.Update(context, _input, kFixedDt);
    }
  }
};

TEST(Audio, ShotSoundIsTriggeredOnce)
{
  // Prepare : une partie lancée
  AudioGameFixture game;
  game.machine.Start(game.context);
  game.Step(PressEnter());

  // Run : Espace appuyé, puis maintenu 9 pas (aucun nouvel appui)
  game.Step(PressSpace());
  game.Step(NoInput(), 9);

  // Check : 1 seul son de tir, pas 10
  EXPECT_EQ(game.sink.GetCount(SoundId::kShot), 1);
}

TEST(Audio, CageBreakSoundIsUnique)
{
  // Prepare
  FakeAudioSink sink;
  AudioFeedback audio(&sink);

  // Run : deux chocs assez forts sur la même cage (4 puis 5 m/s)
  audio.OnCageBroken();
  audio.OnCageBroken();

  // Check : un seul son de cage cassée
  EXPECT_EQ(sink.GetCount(SoundId::kCageBreak), 1);
}

TEST(Audio, GameOverSoundOnEntryOnly)
{
  // Prepare : partie lancée, puis victoire
  AudioGameFixture game;
  game.machine.Start(game.context);
  game.Step(PressEnter());
  game.context.pending_cage_destructions = 1;
  game.Step(NoInput());
  ASSERT_EQ(game.machine.GetCurrentId(), GameStateId::kGameOver);

  // Run : 120 pas dans GameOver
  game.Step(NoInput(), 120);

  // Check : 1 seul son de victoire, aucun son de défaite
  EXPECT_EQ(game.sink.GetCount(SoundId::kWin), 1);
  EXPECT_EQ(game.sink.GetCount(SoundId::kLose), 0);
}

TEST(Audio, ImpactSoundOnlyForSignificantEnter)
{
  // Prepare
  FakeAudioSink sink;
  AudioFeedback audio(&sink);
  CollisionEvent strong_hit;
  strong_hit.phase = CollisionPhase::kEnter;
  strong_hit.impact_speed = 4.0f;
  CollisionEvent soft_touch = strong_hit;
  soft_touch.impact_speed = 0.5f;
  CollisionEvent separation = strong_hit;
  separation.phase = CollisionPhase::kExit;

  // Run
  audio.OnCollision(strong_hit);
  audio.OnCollision(soft_touch);
  audio.OnCollision(separation);

  // Check : seul le vrai choc a fait du bruit
  EXPECT_EQ(sink.GetCount(SoundId::kImpact), 1);
}

TEST(Audio, CageBreakSoundPlaysAgainAfterReset)
{
  // Prepare
  FakeAudioSink sink;
  AudioFeedback audio(&sink);
  audio.OnCageBroken();

  // Run
  audio.Reset();
  audio.OnCageBroken();

  // Check
  EXPECT_EQ(sink.GetCount(SoundId::kCageBreak), 2);
}

}  // namespace
}  // namespace siege_lab
