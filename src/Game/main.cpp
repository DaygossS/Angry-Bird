#include "raylib.h"

#include "resource_dir.h"
#include "WorldConvention.h"
#include "camera_manager.h"
#include "static_camera.h"
#include "orbit_camera.h"
#include "input_snapshot.h"
#include "free_camera.h"
#include "fps_camera.h"

int main()
{
  SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI | FLAG_MSAA_4X_HINT);
  InitWindow(1280, 720, "SiegeLab");
  SearchAndSetResourceDir("resources");


  const cyclone::Vector3 launcher = SiegeLab::GetLauncherPosition();

  siege_lab::InputSnapshot input;

  siege_lab::StaticCamera static_cam_p(
    { -1.0f, 15.0f, 20.0f }, { -1.0f, 0.0f, 0.0f },
    siege_lab::StaticProjection::kPerspective);

  siege_lab::StaticCamera static_cam_o(
    { -1.0f, 15.0f, 20.0f }, { -1.0f, 0.0f, 0.0f },
    siege_lab::StaticProjection::kOrthographic);
  
  // Même point de vue de départ que la caméra fixe : elle est 15 m plus haut
  // et 20 m en arrière de la cible, donc distance = racine(15² + 20²) = 25 m
  // et pitch = atan(15 / 20) ≈ 36.87° ; yaw = 0° car elle est sur +Z.
  siege_lab::OrbitCamera orbit_cam({ -1.0f, 0.0f, 0.0f }, 25.0f, 90.0f);
  orbit_cam.SetAngles(0.0f, 36.87f);

  siege_lab::FpsCamera fps_cam(3.0f, 0.5f);

  siege_lab::FreeCamera free_cam({ -8.0f, 2.0f, 0.0f }, 0.0f, 0.0f, 5.0f);
  // Part de 5 m/s, gagne 10 m/s chaque seconde, plafonne à 20 m/s.
  free_cam.SetAcceleration(10.0f, 20.0f);

  siege_lab::CameraManager manager;
  manager.SetActive(&static_cam_p);

  while(!WindowShouldClose())
  {
    input.orbit_drag_held = IsMouseButtonDown(MOUSE_BUTTON_RIGHT);
    input.mouse_delta = GetMouseDelta();
    input.wheel_move = GetMouseWheelMove();
    input.orbit_axis_x = IsKeyDown(KEY_RIGHT) - IsKeyDown(KEY_LEFT);
    input.orbit_axis_y = IsKeyDown(KEY_UP) - IsKeyDown(KEY_DOWN);
    input.move_up = IsKeyDown(KEY_PAGE_UP) - IsKeyDown(KEY_PAGE_DOWN);
    input.move_forward = IsKeyDown(KEY_UP) - IsKeyDown(KEY_DOWN);
    input.move_right = IsKeyDown(KEY_RIGHT) - IsKeyDown(KEY_LEFT);

    if(IsKeyPressed(KEY_F1)) {
      manager.SetActive(&static_cam_p);
    }
    if(IsKeyPressed(KEY_F2)) {
      manager.SetActive(&static_cam_o);
    }
    if(IsKeyPressed(KEY_F3)) {
      manager.SetActive(&orbit_cam);
    }
    if(IsKeyPressed(KEY_F4)) {
      manager.SetActive(&fps_cam);
    }
    if(IsKeyPressed(KEY_F5)) {
      manager.SetActive(&free_cam);
    }


    manager.Update(input, GetFrameTime());
    BeginDrawing();
    ClearBackground(RAYWHITE);

    BeginMode3D(manager.GetCamera());
    DrawPlane({ 0.0f, 0.0f, 0.0f }, { 40.0f, 20.0f }, LIGHTGRAY);
    DrawGrid(40, 1.0f);
    DrawSphere({ static_cast<float>(launcher.x), static_cast<float>(launcher.y),
      static_cast<float>(launcher.z) }, 0.3f, ORANGE);

    DrawCube({ 6.0f, 1.5f, 0.0f }, 0.5f, 3.0f, 0.5f, DARKBLUE);
    EndMode3D();

    DrawText("SiegeLab - setup OK (raylib + Cyclone + SiegeLabCore)", 20, 20, 20, DARKGRAY);
    DrawFPS(20, 50);
    EndDrawing();
  }

  CloseWindow();
  return 0;
}
