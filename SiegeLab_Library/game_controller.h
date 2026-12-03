#ifndef SIEGE_LAB_GAME_CONTROLLER_H_
#define SIEGE_LAB_GAME_CONTROLLER_H_

#include <array>

#include "audio_feedback.h"
#include "camera_manager.h"
#include "fps_camera.h"
#include "free_camera.h"
#include "game_context.h"
#include "game_over_state.h"
#include "game_state_machine.h"
#include "input_snapshot.h"
#include "orbit_camera.h"
#include "playing_state.h"
#include "sound_bank.h"
#include "start_state.h"
#include "static_camera.h"

namespace siege_lab
{
enum class InputAction
{
  kStart,
  kRestart,
  kFire,
  kNextCamera,
  kDebugDestroyCage,
  kCount
};
inline constexpr int kInputActionCount =
    static_cast<int>(InputAction::kCount);

struct KeyBinding
{
  int key;
  InputAction action;
};

class GameController
{
 public:
  GameController();

  void Run();

  void ProcessInput();
  void FixedTick(float _dt);
  void Restart();
  void OnCageDestroyed();
  void Draw() const;

  GameStateId GetStateId() const;
  const GameContext& GetContext() const;

 private:
  void SetupCameras();
  void ReadActions();
  void SetActionPressed(InputAction _action);
  void ReadAxes();
  void ConsumePressedActions();
  void LaunchProjectile();
  void UpdateTemporaryProjectile(float _dt);
  void DrawScene() const;
  void DrawHud() const;

  SoundBank m_sound_bank;
  AudioFeedback m_audio_feedback;

  StaticCamera m_static_perspective;
  StaticCamera m_static_orthographic;
  OrbitCamera m_orbit_camera;
  FpsCamera m_fps_camera;
  FreeCamera m_free_camera;
  CameraManager m_camera_manager;

  StartState m_start_state;
  PlayingState m_playing_state;
  GameOverState m_game_over_state;
  GameStateMachine m_state_machine;
  GameContext m_context;

  InputSnapshot m_input;
  std::array<bool, kInputActionCount> m_was_down{};

  float m_time_accumulator = 0.0f;
  float m_temporary_flight_time = 0.0f;
};

}  // namespace siege_lab

#endif  // SIEGE_LAB_GAME_CONTROLLER_H_
