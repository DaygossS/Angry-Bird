#include "pch.h"
#include "game_controller.h"

#include <algorithm>

#include "raylib.h"

#include "WorldConvention.h"

namespace siege_lab
{

namespace
{

constexpr float kFixedDeltaTime = 1.0f / 60.0f;  // énoncé : dt fixe
// Si une frame dure très longtemps (point d'arrêt, fenêtre déplacée...),
// on ne rattrape pas plus de 0.25 s d'un coup, sinon le jeu « gèle ».
constexpr float kMaxFrameTime = 0.25f;
// TEMPORAIRE : durée du faux vol, en attendant le vrai projectile.
constexpr float kTemporaryFlightDuration = 1.5f;

// Le tableau de touches (énoncé 00, tableau « Controls »).
// ⚠️ Ton binôme a la même idée dans son InputController (branche S1,
// tableau raylibKeys) : à la fusion, gardez UN seul des deux.
constexpr KeyBinding kKeyBindings[] = {
    {KEY_ENTER, InputAction::kStart},
    {KEY_R, InputAction::kRestart},
    {KEY_SPACE, InputAction::kFire},
    {KEY_C, InputAction::kNextCamera},
    {KEY_K, InputAction::kDebugDestroyCage},
};

// Un axe de -1 à +1 à partir de deux touches : +1 si la touche « plus »
// est enfoncée, -1 si c'est la « moins », 0 si aucune (ou les deux).
float ReadAxis(int _positive_key, int _negative_key)
{
  return static_cast<float>(IsKeyDown(_positive_key))
         - static_cast<float>(IsKeyDown(_negative_key));
}

// raylib et Cyclone ont chacun leur Vector3 : conversion de l'un à l'autre.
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
  // Appelle StartState::OnEnter : la partie est prête dès le départ.
  m_state_machine.Start(m_context);
}

void GameController::SetupCameras()
{
  // Même point de vue que la caméra fixe : 25 m = racine(15² + 20²),
  // 36.87° = atan(15 / 20).
  m_orbit_camera.SetStartAngles(0.0f, 36.87f);
  m_free_camera.SetAcceleration(10.0f, 20.0f);
  // L'ordre d'ajout = l'ordre de défilement avec la touche C.
  m_camera_manager.AddCamera(&m_static_perspective);
  m_camera_manager.AddCamera(&m_static_orthographic);
  m_camera_manager.AddCamera(&m_orbit_camera);
  m_camera_manager.AddCamera(&m_free_camera);
  m_camera_manager.AddCamera(&m_fps_camera);
}

void GameController::Run()
{
  m_sound_bank.Load();  // la carte son est ouverte par le main
  while (!WindowShouldClose())
  {
    ProcessInput();
    // Les caméras bougent à chaque FRAME, comme la souris.
    m_camera_manager.Update(m_input, GetFrameTime());
    m_input.next_camera_pressed = false;
    // Le jeu avance par pas FIXES : à 30 FPS, 2 pas par frame ; à 144 FPS,
    // souvent 0. La partie va donc à la même vitesse sur tous les PC.
    m_time_accumulator =
        std::min(m_time_accumulator + GetFrameTime(), kMaxFrameTime);
    while (m_time_accumulator >= kFixedDeltaTime)
    {
      FixedTick(kFixedDeltaTime);
      m_time_accumulator -= kFixedDeltaTime;
    }
    Draw();
  }
  m_sound_bank.Unload();  // AVANT que le main ferme la carte son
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
    // APPUI = enfoncée maintenant MAIS pas à la frame d'avant.
    if (is_down && !m_was_down[index])
    {
      SetActionPressed(binding.action);
    }
    m_was_down[index] = is_down;
  }
}

// On met le drapeau à true, mais on ne le remet JAMAIS à false ici : c'est
// FixedTick qui le « consomme ». Sinon, à 144 FPS, un appui fait pendant
// une frame sans pas de jeu serait perdu.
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
  // Les axes sont « continus » : on les relit en entier à chaque frame.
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
  // Les états DEMANDENT, le GameController FAIT (voir game_context.h).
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
  // Un appui ne doit compter qu'UNE fois, même si on fait 2 pas dans la
  // même frame : après le 1er pas, on l'efface.
  m_input.start_pressed = false;
  m_input.restart_pressed = false;
  m_input.fire_pressed = false;
}

void GameController::LaunchProjectile()
{
  // TEMPORAIRE : ici viendra le vrai tir (Launcher + Projectile Cyclone de
  // la branche S1). En attendant, on simule un vol de 1.5 s pour que la
  // machine à états puisse détecter la défaite.
  m_temporary_flight_time = kTemporaryFlightDuration;
}

void GameController::UpdateTemporaryProjectile(float _dt)
{
  // TEMPORAIRE : à remplacer par « le projectile Cyclone est-il encore en
  // mouvement ? » et « les corps sont-ils calmes ? » (énoncé M10, étape 3).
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
  // Plus tard (GS04, GS06), quand les objets de S1 seront fusionnés :
  // se désabonner, vider les paires de collision, détruire les entités
  // (désenregistrer de la physique AVANT de détruire), reconstruire le
  // niveau, se réabonner UNE fois.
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
  // On n'agit pas tout de suite : on ajoute un événement, et c'est
  // PlayingState qui décidera au prochain pas si c'est une victoire.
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
  // TEMPORAIRE : la cage de l'énoncé (centre (3.6, 0.65, 0), 0.7 × 1.3 ×
  // 1 m), en fil de fer, tant qu'elle n'est pas cassée. Sera remplacée par
  // le vrai CageBlock (M8).
  if (m_context.cages_left > 0)
  {
    DrawCubeWires({3.6f, 0.65f, 0.0f}, 0.7f, 1.3f, 1.0f, RED);
  }
}

// La police par défaut de raylib n'a pas d'accents : textes sans accent.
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
