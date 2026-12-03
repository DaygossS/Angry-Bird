#include "raylib.h"

#include "game_controller.h"
#include "resource_dir.h"

// Le main ne fait plus que préparer raylib (fenêtre + carte son) et
// laisser la main au GameController, qui fait tourner tout le jeu..
int main()
{
  SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI | FLAG_MSAA_4X_HINT);
  InitWindow(1280, 720, "SiegeLab");
  InitAudioDevice();  // AVANT de charger les sons (énoncé M11)
  SearchAndSetResourceDir("resources");
  {
    siege_lab::GameController game;
    game.Run();
  }  // game est détruit ICI : ses sons sont libérés avant la suite
  CloseAudioDevice();  // APRÈS avoir libéré les sons (énoncé M11)
  CloseWindow();
  return 0;
}
