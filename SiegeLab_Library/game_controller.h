#ifndef SIEGE_LAB_GAME_CONTROLLER_H_
#define SIEGE_LAB_GAME_CONTROLLER_H_

#include <array>

#include <cyclone/core.h>

#include "InputController.h"
#include "Launcher.h"
#include "audio_feedback.h"
#include "camera_manager.h"
#include "damage_system.h"
#include "explosion_system.h"
#include "fps_camera.h"
#include "free_camera.h"
#include "game_context.h"
#include "game_over_state.h"
#include "game_state_machine.h"
#include "ghost_trajectory.h"
#include "input_snapshot.h"
#include "orbit_camera.h"
#include "physics_world.h"
#include "playing_state.h"
#include "scene_objects.h"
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
  void SubscribeListeners();
  void ResetLauncherAndCameras();
  void ReadActions();
  void SetActionPressed(InputAction _action);
  void ReadAxes();
  void ReadLauncherKeys();
  void ConsumePressedActions();
  void UpdateLauncher(float _dt);
  void UpdateGhost();
  void LaunchProjectile();
  EntityId SpawnProjectile(const ShotSettings& _shot);
  void StepPhysics(float _dt);
  void FlushRemovals();
  void UpdateProjectileState(float _dt);
  void DrawScene() const;
  void DrawLauncher() const;
  void DrawTrajectory() const;
  void DrawHud() const;
  void DrawPlayingHud() const;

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

  InputController m_input_controller;
  InputSnapshot m_input;
  std::array<bool, kInputActionCount> m_was_down{};

  Launcher m_launcher;
  GhostResult m_ghost;

  // Ordre important : la physique et la scène avant ceux qui les utilisent
  PhysicsWorld m_world;
  SceneObjects m_scene;
  DamageSystem m_damage;
  ExplosionSystem m_explosions;
  EntityId m_active_projectile;
  float m_flight_time = 0.0f;

  float m_time_accumulator = 0.0f;
};

}  // namespace siege_lab

#endif  // SIEGE_LAB_GAME_CONTROLLER_H_
