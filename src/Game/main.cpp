#include "raylib.h"

#include "game_controller.h"
#include "resource_dir.h"

int main()
{
  SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI | FLAG_MSAA_4X_HINT);
  InitWindow(1280, 720, "SiegeLab");
  // Carte son ouverte avant le chargement des sons
  InitAudioDevice();
  SearchAndSetResourceDir("resources");
  {
    siege_lab::GameController game;
    game.Run();
  }  // détruit avant CloseAudioDevice
  CloseAudioDevice();
  CloseWindow();
  return 0;
}
