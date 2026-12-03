#include "raylib.h"

#include "game_controller.h"
#include "resource_dir.h"
#include "WorldConvention.h"
#include "InputController.h"
#include "Launcher.h"
#include "TrajectoryPredictor.h"

int main() {

    SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI | FLAG_MSAA_4X_HINT);
    InitWindow(1280, 720, "SiegeLab");
    SearchAndSetResourceDir("resources");

    const cyclone::Vector3 launcher = SiegeLab::GetLauncherPosition();
    const Vector3 spherePosition = { static_cast<float>(launcher.x), static_cast<float>(launcher.y), static_cast<float>(launcher.z) };
    const float sphereRadius = 0.3f;

    Launcher launcherObject;
    TrajectoryPredictor predictor;

    Camera3D camera = {};
    camera.position = { 0.0f, 8.0f, 18.0f };
    camera.target = { 0.0f, 1.0f, 0.0f };
    camera.up = { 0.0f, 1.0f, 0.0f };
    camera.fovy = 45.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    InputController inputController;

    while (!WindowShouldClose()) {


        const siege_lab::InputSnapshot input = inputController.capture();
        launcherObject.aim(input, GetFrameTime());
        const std::vector<cyclone::Vector3> points = predictor.Predict(launcherObject.shotSettings());

        inputController.Selecting(camera, spherePosition, sphereRadius);
        inputController.UpdateGestures();

        BeginDrawing();
        ClearBackground(RAYWHITE);

        BeginMode3D(camera);
        DrawPlane({ 0.0f, 0.0f, 0.0f }, { 40.0f, 20.0f }, LIGHTGRAY);
        DrawGrid(40, 1.0f);

        if (inputController.IsSelected())
        {
            DrawSphere(spherePosition, sphereRadius, RED);
            DrawSphereWires(spherePosition, sphereRadius + 0.1f, 12, 12, GREEN);
        }
        else
        {
            DrawSphere(spherePosition, sphereRadius, ORANGE);
        }

        for (size_t i = 1; i < points.size(); i++)
        {
            const Vector3 a = { static_cast<float>(points[i - 1].x), static_cast<float>(points[i - 1].y), static_cast<float>(points[i - 1].z) };
            const Vector3 b = { static_cast<float>(points[i].x), static_cast<float>(points[i].y), static_cast<float>(points[i].z) };
            DrawLine3D(a, b, RED);
        }

        DrawCube({ 6.0f, 1.5f, 0.0f }, 0.5f, 3.0f, 0.5f, DARKBLUE);
        EndMode3D();

        DrawText("SiegeLab - setup OK (raylib + Cyclone + SiegeLabCore)", 20, 20, 20, DARKGRAY);
        DrawText("Click on the ANGRYYY BIRD with your mouse!", 20, 80, 20, DARKGRAY);
        if (inputController.IsSelected())
        {
            DrawText("ANGRY BIRD SELECTED", (GetScreenWidth() - MeasureText("ANGRY BIRD SELECTED", 30)) / 2, 60, 30, GREEN);
        }

        if (IsKeyDown(KEY_A)) {

            DrawText("Z-", 20, 110, 20, DARKGRAY);
        }
        else if (IsKeyDown(KEY_D)) {
            DrawText("Z+", 20, 110, 20, DARKGRAY);
        }
        if (IsKeyDown(KEY_W)) {
            DrawText("Y-", 20, 110, 20, DARKGRAY);
        }
        else if (IsKeyDown(KEY_S)) {
            DrawText("Y+", 20, 110, 20, DARKGRAY);
        }
        if (IsKeyDown(KEY_Q)) {
            DrawText("Speed-", 20, 110, 20, DARKGRAY);
        }
        else if (IsKeyDown(KEY_E)) {
            DrawText("Speed+", 20, 110, 20, DARKGRAY);
        }

        if (input.keys[(int)siege_lab::E_Keys::One]) {
            DrawText("Standard Projectile", 20, 140, 20, DARKGRAY);
        }
        else if (input.keys[(int)siege_lab::E_Keys::Two]) {
            DrawText("Heavy Projectile", 20, 140, 20, DARKGRAY);
        }
        else if (input.keys[(int)siege_lab::E_Keys::Space]) {
            DrawText("Fire !!!", 20, 140, 20, DARKGRAY);
        }

        inputController.DrawGestureMessage();
        DrawFPS(20, 50);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}