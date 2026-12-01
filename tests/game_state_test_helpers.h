#ifndef SIEGE_LAB_TESTS_GAME_STATE_TEST_HELPERS_H_
#define SIEGE_LAB_TESTS_GAME_STATE_TEST_HELPERS_H_

#include "game_context.h"
#include "game_over_state.h"
#include "game_state_machine.h"
#include "input_snapshot.h"
#include "playing_state.h"
#include "start_state.h"

namespace siege_lab
{
namespace test
{

inline constexpr float kFixedDt = 1.0f / 60.0f;

// Une partie complète SANS fenêtre : les 3 vrais états, la machine et le
// contexte. Chaque test en crée une neuve (« fresh fixture », énoncé).
struct GameFixture
{
  StartState start;
  PlayingState playing;
  GameOverState game_over;
  GameStateMachine machine{&start, &playing, &game_over};
  GameContext context;

  // Fait _count pas de jeu avec la même entrée.
  void Step(const InputSnapshot& _input, int _count = 1)
  {
    for (int step = 0; step < _count; ++step)
    {
      machine.Update(context, _input, kFixedDt);
    }
  }
};

// Des entrées toutes prêtes : « le joueur vient d'appuyer sur ... ».
inline InputSnapshot PressEnter()
{
  InputSnapshot input;
  input.start_pressed = true;
  return input;
}

inline InputSnapshot PressR()
{
  InputSnapshot input;
  input.restart_pressed = true;
  return input;
}

inline InputSnapshot PressSpace()
{
  InputSnapshot input;
  input.fire_pressed = true;
  return input;
}

// Aucune touche appuyée (ou une touche MAINTENUE : l'appui est passé).
inline InputSnapshot NoInput()
{
  return InputSnapshot{};
}

}  // namespace test
}  // namespace siege_lab

#endif  // SIEGE_LAB_TESTS_GAME_STATE_TEST_HELPERS_H_
