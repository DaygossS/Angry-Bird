#ifndef SIEGE_LAB_GAME_CONTEXT_H_
#define SIEGE_LAB_GAME_CONTEXT_H_

namespace siege_lab
{

// =========================================================================
// GameContext — les DONNÉES de la partie (énoncé M10, « context »)
// =========================================================================
// Les états (Start, Playing, GameOver) ne gardent presque rien eux-mêmes :
// ils lisent et modifient ce GameContext, que la machine leur passe à
// chaque appel. C'est le « context » des diagrammes de l'énoncé.
// C'est une struct (données passives) : champs en snake_case, sans m_.
// =========================================================================

// Résultat de la partie : stocké ici, PAS un 4e état (énoncé M10).
enum class GameResult
{
  kNone,
  kWin,
  kLose
};

// Réglages de partie (valeurs des tests de l'énoncé).
inline constexpr int kStartingRounds = 3;       // projectiles par partie
inline constexpr int kStartingCages = 1;        // une seule cage
inline constexpr int kCageScore = 100;          // points par cage détruite
inline constexpr float kMinRestTime = 1.0f;     // GS03 : repos minimum (s)
inline constexpr float kSettlingTimeout = 5.0f; // GS09 : attente max (s)

struct GameContext
{
  // --- État de la partie ---
  int rounds_left = kStartingRounds;
  int cages_left = kStartingCages;
  int score = 0;
  int shots_fired = 0;
  GameResult result = GameResult::kNone;

  // --- Rempli par le GameController (la physique), lu par les états ---
  bool projectile_in_flight = false;   // un projectile vole encore
  bool world_is_quiet = true;          // plus rien ne bouge (ou presque)
  int pending_cage_destructions = 0;   // événements « cage détruite »
                                       // reçus depuis le dernier pas

  // --- Rempli par les états, lu par le GameController ---
  bool fire_requested = false;    // « crée UN projectile maintenant »
  bool reset_requested = false;   // « reconstruis la scène » (GS04, GS06)

  // --- Minuteries de PlayingState pour la défaite (GS03, GS09) ---
  float rest_time = 0.0f;         // depuis combien de temps tout est calme
  float settling_time = 0.0f;     // depuis combien de temps on attend
};

}  // namespace siege_lab

#endif  // SIEGE_LAB_GAME_CONTEXT_H_
