#include "pch.h"
#include "game_controller.h"

#include <algorithm>
#include <iterator>
#include <vector>

#include "raylib.h"

#include "WorldConvention.h"
#include "level_builder.h"
#include "projectile.h"

namespace siege_lab
{
namespace
{
constexpr float kFixedDeltaTime = 1.0f / 60.0f;
constexpr float kMaxFrameTime = 0.25f;
constexpr float kLauncherRadius = 0.3f;
// Tir de référence de l'énoncé : il touche le bas du pilier
constexpr float kStartYaw = 0.0f;
constexpr float kStartPitch = 26.0f;
constexpr float kStartSpeed = 16.0f;
constexpr float kStopSpeed = 0.3f;
constexpr float kMaxFlightTime = 8.0f;
constexpr float kQuietSpeed = 0.15f;

constexpr KeyBinding kKeyBindings[] = {
    {KEY_ENTER, InputAction::kStart},
    {KEY_R, InputAction::kRestart},
    {KEY_SPACE, InputAction::kFire},
    {KEY_C, InputAction::kNextCamera},
};

float ReadAxis(int _positive_key, int _negative_key)
{
  return static_cast<float>(IsKeyDown(_positive_key))
         - static_cast<float>(IsKeyDown(_negative_key));
}

float RadiusOf(ProjectileKind _kind)
{
  switch (_kind)
  {
    case ProjectileKind::Heavy:
      return 0.36f;
    case ProjectileKind::Explosive:
      return 0.32f;
    default:
      return 0.28f;
  }
}

const char* NameOf(ProjectileKind _kind)
{
  switch (_kind)
  {
    case ProjectileKind::Heavy:
      return "lourd";
    case ProjectileKind::Explosive:
      return "explosif";
    default:
      return "standard";
  }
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
      m_state_machine(&m_start_state, &m_playing_state, &m_game_over_state),
      m_damage(&m_scene),
      m_explosions(&m_scene)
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
  ReadLauncherKeys();
  m_input_controller.UpdateGestures();
  m_input_controller.Selecting(m_camera_manager.GetCamera(),
                               ToRaylib(SiegeLab::GetLauncherPosition()),
                               kLauncherRadius);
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

void GameController::ReadLauncherKeys()
{
  // Les touches du lanceur viennent du tableau de l'InputController
  const InputSnapshot captured = m_input_controller.capture();
  std::copy(std::begin(captured.keys), std::end(captured.keys),
            std::begin(m_input.keys));
}

void GameController::FixedTick(float _dt)
{
  UpdateLauncher(_dt);
  m_state_machine.Update(m_context, m_input, _dt);
  ConsumePressedActions();
  if (m_context.fire_requested)
  {
    m_context.fire_requested = false;
    LaunchProjectile();
  }
  StepPhysics(_dt);
  UpdateProjectileState(_dt);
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

void GameController::UpdateLauncher(float _dt)
{
  // On ne vise que pendant la partie, et pas pendant qu'un tir vole
  if (m_state_machine.GetCurrentId() != GameStateId::kPlaying
      || m_context.projectile_in_flight)
  {
    return;
  }
  m_launcher.aim(m_input, _dt);
  UpdateGhost();
}

void GameController::UpdateGhost()
{
  const ShotSettings shot = m_launcher.shotSettings();
  GhostShot ghost;
  ghost.start = shot.origin;
  ghost.velocity = shot.direction * shot.speed;
  ghost.radius = RadiusOf(shot.projectileKind);
  ghost.acceleration = cyclone::Vector3(0.0f, kGravity, 0.0f);
  std::vector<GhostObstacle> obstacles;
  m_scene.ForEach([&obstacles](const GameEntity& _entity) {
    GhostObstacle obstacle;
    if (_entity.GetGhostObstacle(obstacle))
    {
      obstacles.push_back(obstacle);
    }
  });
  m_ghost = PredictUntilContact(ghost, obstacles, true);
}

void GameController::LaunchProjectile()
{
  const ShotSettings shot = m_launcher.shotSettings();
  m_active_projectile = SpawnProjectile(shot);
  m_flight_time = 0.0f;
  GameEntity* projectile = m_scene.Get(m_active_projectile);
  if (projectile != nullptr && projectile->IsExplosive())
  {
    m_explosions.Arm(m_active_projectile);
  }
}

EntityId GameController::SpawnProjectile(const ShotSettings& _shot)
{
  EntityId id;
  if (_shot.projectileKind == ProjectileKind::Heavy)
  {
    id = m_scene.CreateEntity<HeavyProjectile>(_shot.origin);
  }
  else if (_shot.projectileKind == ProjectileKind::Explosive)
  {
    id = m_scene.CreateEntity<ExplosiveProjectile>(_shot.origin);
  }
  else
  {
    id = m_scene.CreateEntity<StandardProjectile>(_shot.origin);
  }
  // On vient de le créer comme un Projectile : la conversion est sûre
  Projectile* projectile = static_cast<Projectile*>(m_scene.Get(id));
  if (projectile != nullptr)
  {
    projectile->RegisterPhysics(m_world);
    projectile->Fire(_shot);
  }
  return id;
}

void GameController::StepPhysics(float _dt)
{
  // Forces, puis UN pas de physique, puis horloge des explosions
  m_explosions.ApplyForces(_dt);
  m_world.Step(_dt);
  m_explosions.Update(_dt);
  for (int broken = m_damage.TakeBrokenCount(); broken > 0; --broken)
  {
    OnCageDestroyed();
  }
  FlushRemovals();
}

void GameController::FlushRemovals()
{
  // On oublie les corps partout AVANT de les détruire
  for (const EntityId id : m_scene.GetPendingRemovals())
  {
    GameEntity* entity = m_scene.Get(id);
    if (entity != nullptr)
    {
      m_explosions.ForgetBody(&entity->GetBody());
    }
    if (id == m_active_projectile)
    {
      m_active_projectile = EntityId{};
    }
  }
  m_scene.FlushRemovals(m_world);
}

void GameController::UpdateProjectileState(float _dt)
{
  m_context.world_is_quiet = m_world.IsQuiet(kQuietSpeed);
  GameEntity* projectile = m_scene.Get(m_active_projectile);
  if (projectile == nullptr)
  {
    m_context.projectile_in_flight = m_explosions.GetActiveCount() > 0;
    return;
  }
  m_flight_time += _dt;
  const cyclone::RigidBody& body = projectile->GetBody();
  const bool moving = body.getAwake()
                      && body.getVelocity().magnitude() > kStopSpeed;
  m_context.projectile_in_flight = moving && m_flight_time < kMaxFlightTime;
  m_fps_camera.SetFollowTarget(ToRaylib(body.getPosition()),
                               ToRaylib(body.getVelocity()));
}

void GameController::Restart()
{
  // Désabonner, vider l'historique, détruire, reconstruire, réabonner
  m_world.GetDispatcher().UnsubscribeAll();
  m_explosions.Clear();
  m_scene.Clear(m_world);
  m_world.Reset();
  m_damage.Reset();
  m_audio_feedback.Reset();
  m_active_projectile = EntityId{};
  LevelBuilder::BuildSiegeLevel(m_scene, m_world, m_damage);
  SubscribeListeners();
  ResetLauncherAndCameras();
  UpdateGhost();
}

void GameController::SubscribeListeners()
{
  CollisionEventDispatcher& dispatcher = m_world.GetDispatcher();
  dispatcher.Subscribe(&m_damage);
  dispatcher.Subscribe(&m_audio_feedback);
  dispatcher.Subscribe(&m_explosions);
}

void GameController::ResetLauncherAndCameras()
{
  m_launcher.setAim(kStartYaw, kStartPitch);
  m_launcher.setSpeed(kStartSpeed);
  m_launcher.setProjectileKind(ProjectileKind::Standard);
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
  DrawLauncher();
  m_scene.ForEach([](const GameEntity& _entity) { _entity.Draw(); });
  DrawTrajectory();
}

void GameController::DrawLauncher() const
{
  const ::Vector3 position = ToRaylib(SiegeLab::GetLauncherPosition());
  if (m_input_controller.IsSelected())
  {
    DrawSphere(position, kLauncherRadius, RED);
    DrawSphereWires(position, kLauncherRadius + 0.1f, 12, 12, GREEN);
  }
  else
  {
    DrawSphere(position, kLauncherRadius, ORANGE);
  }
}

void GameController::DrawTrajectory() const
{
  if (m_state_machine.GetCurrentId() != GameStateId::kPlaying
      || m_context.projectile_in_flight)
  {
    return;
  }
  const std::vector<cyclone::Vector3>& points = m_ghost.points;
  for (std::size_t i = 1; i < points.size(); ++i)
  {
    DrawLine3D(ToRaylib(points[i - 1]), ToRaylib(points[i]), RED);
  }
  // Le fantôme s'arrête au premier contact : on marque le point d'impact
  if (m_ghost.hit && !points.empty())
  {
    DrawSphereWires(ToRaylib(points.back()),
                    RadiusOf(m_launcher.shotSettings().projectileKind), 8,
                    8, RED);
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
    DrawPlayingHud();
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

void GameController::DrawPlayingHud() const
{
  const ShotSettings shot = m_launcher.shotSettings();
  DrawText(TextFormat("Projectiles : %d   Score : %d",
                      m_context.rounds_left, m_context.score),
           20, 20, 20, DARKGRAY);
  DrawText(TextFormat("Vitesse : %.1f m/s   Projectile : %s",
                      static_cast<float>(shot.speed),
                      NameOf(shot.projectileKind)),
           20, 45, 20, DARKGRAY);
  DrawText("[A/D W/S] viser  [Q/E] puissance  [1/2/3] type  [Espace] tirer",
           20, 75, 20, GRAY);
  DrawText("[C] camera  [R] menu", 20, 100, 20, GRAY);
  m_input_controller.DrawGestureMessage();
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
