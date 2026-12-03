#include "pch.h"
#include "game_controller.h"

#include <algorithm>

#include "raylib.h"

#include "WorldConvention.h"

namespace siege_lab
{
namespace
{
constexpr float kFixedDeltaTime = 1.0f / 60.0f;
constexpr float kMaxFrameTime = 0.25f;
constexpr float kTemporaryFlightDuration = 1.5f;

constexpr KeyBinding kKeyBindings[] = {
    {KEY_ENTER, InputAction::kStart},
    {KEY_R, InputAction::kRestart},
    {KEY_SPACE, InputAction::kFire},
    {KEY_C, InputAction::kNextCamera},
    // TEMPORAIRE (debug)
    {KEY_K, InputAction::kDebugDestroyCage},
};

float ReadAxis(int _positive_key, int _negative_key)
{
  return static_cast<float>(IsKeyDown(_positive_key))
         - static_cast<float>(IsKeyDown(_negative_key));
}

::Vector3 ToRaylib(const cyclone::Vector3& _vector)
{
  return {static_cast<float>(_vector.x), static_cast<float>(_vector.y),
          static_cast<float>(_vector.z)};
}

}  // namespace

GameController::GameController()
    : m_audio_feedback(&m_sound_bank),
      m_static_perspective({-1.0f, 15.0f, 20.0f}, {-1.0f, 0.0f, 0.0f},
                           StaticProjection::kPerspective),
      m_static_orthographic({-1.0f, 15.0f, 20.0f}, {-1.0f, 0.0f, 0.0f},
                            StaticProjection::kOrthographic),
      m_orbit_camera({-1.0f, 0.0f, 0.0f}, 25.0f, 90.0f),
      m_fps_camera(3.0f, 0.5f),
      m_free_camera({-8.0f, 2.0f, 0.0f}, 0.0f, 0.0f, 5.0f),
      m_playing_state(&m_audio_feedback),
      m_game_over_state(&m_audio_feedback),
      m_state_machine(&m_start_state, &m_playing_state, &m_game_over_state)
{
  SetupCameras();
  m_state_machine.Start(m_context);
}

void GameController::SetupCameras()
{
  m_orbit_camera.SetStartAngles(0.0f, 36.87f);
  m_free_camera.SetAcceleration(10.0f, 20.0f);
  m_camera_manager.AddCamera(&m_static_perspective);
  m_camera_manager.AddCamera(&m_static_orthographic);
  m_camera_manager.AddCamera(&m_orbit_camera);
  m_camera_manager.AddCamera(&m_free_camera);
  m_camera_manager.AddCamera(&m_fps_camera);
}

void GameController::Run()
{
  m_sound_bank.Load();
  while (!WindowShouldClose())
  {
    ProcessInput();
    m_camera_manager.Update(m_input, GetFrameTime());
    m_input.next_camera_pressed = false;
    // Pas fixe de 1/60 s : même vitesse de jeu quel que soit le FPS
    m_time_accumulator =
        std::min(m_time_accumulator + GetFrameTime(), kMaxFrameTime);
    while (m_time_accumulator >= kFixedDeltaTime)
    {
      FixedTick(kFixedDeltaTime);
      m_time_accumulator -= kFixedDeltaTime;
    }
    Draw();
  }
  m_sound_bank.Unload();
}

void GameController::ProcessInput()
{
  ReadActions();
  ReadAxes();
}

void GameController::ReadActions()
{
  for (const KeyBinding& binding : kKeyBindings)
  {
    const std::size_t index = static_cast<std::size_t>(binding.action);
    const bool is_down = IsKeyDown(binding.key);
    // Appui = enfoncée maintenant mais pas à la frame d'avant
    if (is_down && !m_was_down[index])
    {
      SetActionPressed(binding.action);
    }
    m_was_down[index] = is_down;
  }
}

void GameController::SetActionPressed(InputAction _action)
{
  switch (_action)
  {
    case InputAction::kStart:
      m_input.start_pressed = true;
      break;
    case InputAction::kRestart:
      m_input.restart_pressed = true;
      break;
    case InputAction::kFire:
      m_input.fire_pressed = true;
      break;
    case InputAction::kNextCamera:
      m_input.next_camera_pressed = true;
      break;
    case InputAction::kDebugDestroyCage:
      OnCageDestroyed();
      break;
    case InputAction::kCount:
      break;
  }
}

void GameController::ReadAxes()
{
  m_input.orbit_drag_held = IsMouseButtonDown(MOUSE_BUTTON_RIGHT);
  m_input.mouse_delta = GetMouseDelta();
  m_input.wheel_move = GetMouseWheelMove();
  m_input.orbit_axis_x = ReadAxis(KEY_RIGHT, KEY_LEFT);
  m_input.orbit_axis_y = ReadAxis(KEY_UP, KEY_DOWN);
  m_input.move_forward = ReadAxis(KEY_UP, KEY_DOWN);
  m_input.move_right = ReadAxis(KEY_RIGHT, KEY_LEFT);
  m_input.move_up = ReadAxis(KEY_PAGE_UP, KEY_PAGE_DOWN);
}

void GameController::FixedTick(float _dt)
{
  m_state_machine.Update(m_context, m_input, _dt);
  ConsumePressedActions();
  if (m_context.fire_requested)
  {
    m_context.fire_requested = false;
    LaunchProjectile();
  }
  UpdateTemporaryProjectile(_dt);
  if (m_context.reset_requested)
  {
    m_context.reset_requested = false;
    Restart();
  }
}

void GameController::ConsumePressedActions()
{
  // Un appui ne doit compter qu'une fois, même avec 2 pas par frame
  m_input.start_pressed = false;
  m_input.restart_pressed = false;
  m_input.fire_pressed = false;
}

void GameController::LaunchProjectile()
{
  // TEMPORAIRE : en attendant le vrai projectile (branche S1)
  m_temporary_flight_time = kTemporaryFlightDuration;
}

void GameController::UpdateTemporaryProjectile(float _dt)
{
  if (!m_context.projectile_in_flight)
  {
    return;
  }
  m_temporary_flight_time -= _dt;
  if (m_temporary_flight_time <= 0.0f)
  {
    m_context.projectile_in_flight = false;
  }
}

void GameController::Restart()
{
  m_audio_feedback.Reset();
  m_temporary_flight_time = 0.0f;
  m_static_perspective.Reset();
  m_static_orthographic.Reset();
  m_orbit_camera.Reset();
  m_free_camera.Reset();
  m_fps_camera.Reset();
}

void GameController::OnCageDestroyed()
{
  ++m_context.pending_cage_destructions;
  if (m_state_machine.GetCurrentId() == GameStateId::kPlaying
      && m_context.cages_left > 0)
  {
    m_audio_feedback.OnCageBroken();
  }
}

void GameController::Draw() const
{
  BeginDrawing();
  ClearBackground(RAYWHITE);
  BeginMode3D(m_camera_manager.GetCamera());
  DrawScene();
  EndMode3D();
  DrawHud();
  DrawFPS(GetScreenWidth() - 100, 20);
  EndDrawing();
}

void GameController::DrawScene() const
{
  DrawPlane({0.0f, 0.0f, 0.0f}, {40.0f, 20.0f}, LIGHTGRAY);
  DrawGrid(40, 1.0f);
  DrawSphere(ToRaylib(SiegeLab::GetLauncherPosition()), 0.3f, ORANGE);
  DrawCube({6.0f, 1.5f, 0.0f}, 0.5f, 3.0f, 0.5f, DARKBLUE);
  // TEMPORAIRE : cage provisoire en attendant le CageBlock
  if (m_context.cages_left > 0)
  {
    DrawCubeWires({3.6f, 0.65f, 0.0f}, 0.7f, 1.3f, 1.0f, RED);
  }
}

void GameController::DrawHud() const
{
  const GameStateId state = m_state_machine.GetCurrentId();
  if (state == GameStateId::kStart)
  {
    DrawText("SIEGE LAB", 20, 20, 40, DARKGRAY);
    DrawText("[Entree] jouer   [C] camera suivante", 20, 70, 20, GRAY);
  }
  else if (state == GameStateId::kPlaying)
  {
    DrawText(TextFormat("Projectiles : %d   Score : %d",
                        m_context.rounds_left, m_context.score),
             20, 20, 20, DARKGRAY);
    DrawText("[Espace] tirer  [C] camera  [R] menu  [K] casser la cage",
             20, 50, 20, GRAY);
  }
  else
  {
    const bool won = m_context.result == GameResult::kWin;
    DrawText(won ? "VICTOIRE !" : "DEFAITE...", 20, 20, 40,
             won ? DARKGREEN : MAROON);
    DrawText(TextFormat("Score : %d   [R] recommencer", m_context.score),
             20, 70, 20, GRAY);
  }
}

GameStateId GameController::GetStateId() const
{
  return m_state_machine.GetCurrentId();
}

const GameContext& GameController::GetContext() const
{
  return m_context;
}

}  // namespace siege_lab
