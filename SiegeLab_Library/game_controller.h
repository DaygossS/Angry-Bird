#ifndef SIEGE_LAB_GAME_CONTROLLER_H_
#define SIEGE_LAB_GAME_CONTROLLER_H_

#include <array>

#include "camera_manager.h"
#include "fps_camera.h"
#include "free_camera.h"
#include "game_context.h"
#include "game_over_state.h"
#include "game_state_machine.h"
#include "input_snapshot.h"
#include "orbit_camera.h"
#include "playing_state.h"
#include "start_state.h"
#include "static_camera.h"

namespace siege_lab
{

// =========================================================================
// Le TABLEAU DE TOUCHES (demande du prof : pas de IsKeyPressed partout)
// =========================================================================
// Chaque action « à l'appui » a un numéro. Le tableau kKeyBindings (dans
// game_controller.cpp) dit quelle touche déclenche quelle action. Pour
// changer une touche, on change UNE ligne du tableau, rien d'autre.
enum class InputAction
{
  kStart,
  kRestart,
  kFire,
  kNextCamera,
  kCount  // toujours en dernier : vaut le nombre d'actions (ici 4)
};
inline constexpr int kInputActionCount =
    static_cast<int>(InputAction::kCount);

// Une ligne du tableau : « la touche key déclenche l'action action ».
struct KeyBinding
{
  int key;               // KEY_ENTER, KEY_SPACE... (raylib)
  InputAction action;
};

// =========================================================================
// GameController — le chef d'orchestre (énoncé 00 + M10)
// =========================================================================
// Il POSSÈDE tout (caméras, états, machine, contexte) et fait tourner le
// jeu. Le main ne fait plus qu'ouvrir la fenêtre, créer un GameController
// et appeler Run(). Diagramme de l'énoncé : processInput(), fixedTick(dt),
// restart().
// =========================================================================
class GameController
{
 public:
  GameController();

  // La boucle principale (ce qu'il y a dans le while du main aujourd'hui).
  // Tourne jusqu'à la fermeture de la fenêtre.
  void Run();

  // Lit clavier et souris (raylib) et remplit m_input.
  void ProcessInput();
  // Un pas de jeu de durée fixe (1/60 s) : machine à états, tirs, reset.
  void FixedTick(float _dt);
  // Reconstruit la scène pour une nouvelle partie (touche R, GS04).
  void Restart();
  // À appeler quand la cage est détruite (plus tard : par le DamageSystem
  // de ton binôme). Ajoute un événement dans le contexte.
  void OnCageDestroyed();
  // Dessine toute la frame.
  void Draw() const;

  GameStateId GetStateId() const;
  const GameContext& GetContext() const;

 private:
  // Les deux moitiés de ProcessInput(), pour rester sous 25 lignes.
  void ReadActions();  // tableau de touches -> champs « ..._pressed »
  void ReadAxes();     // souris, molette, flèches -> axes des caméras
  // Les morceaux de Draw().
  void DrawScene() const;  // le monde 3D (sol, lanceur, blocs...)
  void DrawHud() const;    // les textes 2D selon l'état

  // --- Caméras (ce qui est dans le main aujourd'hui) ---
  // ⚠️ L'ORDRE des membres compte : ils sont construits dans cet ordre.
  // Le manager doit venir APRÈS les caméras, la machine APRÈS les états.
  StaticCamera m_static_perspective;
  StaticCamera m_static_orthographic;
  OrbitCamera m_orbit_camera;
  FpsCamera m_fps_camera;
  FreeCamera m_free_camera;
  CameraManager m_camera_manager;

  // --- Machine à états (M10) ---
  StartState m_start_state;
  PlayingState m_playing_state;
  GameOverState m_game_over_state;
  GameStateMachine m_state_machine;
  GameContext m_context;

  // --- Entrées ---
  InputSnapshot m_input;
  // Pour chaque action : la touche était-elle enfoncée à la frame
  // d'avant ? Sert à détecter l'APPUI (enfoncée maintenant, pas avant).
  std::array<bool, kInputActionCount> m_was_down{};

  // Temps pas encore « consommé » par des pas fixes (voir Run()).
  float m_time_accumulator = 0.0f;
};

}  // namespace siege_lab

#endif  // SIEGE_LAB_GAME_CONTROLLER_H_
