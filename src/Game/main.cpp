#include "raylib.h"

#include "resource_dir.h"
#include "WorldConvention.h"
#include "camera_manager.h"
#include "static_camera.h"

int main()
{
  SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI | FLAG_MSAA_4X_HINT);
  InitWindow(1280, 720, "SiegeLab");
  SearchAndSetResourceDir("resources");


  const cyclone::Vector3 launcher = SiegeLab::GetLauncherPosition();


  siege_lab::StaticCamera static_cam_p(
    { -1.0f, 15.0f, 20.0f }, { -1.0f, 0.0f, 0.0f }, siege_lab::StaticProjection::kPerspective);
  siege_lab::StaticCamera static_cam_o(
    { -1.0f, 15.0f, 20.0f }, { -1.0f, 0.0f, 0.0f }, siege_lab::StaticProjection::kOrthographic);


  siege_lab::CameraManager manager;
  manager.SetActive(&static_cam_p);

  while(!WindowShouldClose())
  {
    if(IsKeyPressed(KEY_ONE)) {
      manager.SetActive(&static_cam_p);
    }
    if(IsKeyPressed(KEY_TWO)) {
      manager.SetActive(&static_cam_o);
    }
    BeginDrawing();
    ClearBackground(RAYWHITE);

    BeginMode3D(manager.GetCamera());
    DrawPlane({ 0.0f, 0.0f, 0.0f }, { 40.0f, 20.0f }, LIGHTGRAY);
    DrawGrid(40, 1.0f);
    DrawSphere({ static_cast<float>(launcher.x), static_cast<float>(launcher.y), static_cast<float>(launcher.z) }, 0.3f, ORANGE);
    DrawCube({ 6.0f, 1.5f, 0.0f }, 0.5f, 3.0f, 0.5f, DARKBLUE);
    EndMode3D();

    DrawText("SiegeLab - setup OK (raylib + Cyclone + SiegeLabCore)", 20, 20, 20, DARKGRAY);
    DrawFPS(20, 50);
    EndDrawing();
  }

  CloseWindow();
  return 0;
}
