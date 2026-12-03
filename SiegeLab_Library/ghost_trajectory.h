#ifndef SIEGE_LAB_GHOST_TRAJECTORY_H_
#define SIEGE_LAB_GHOST_TRAJECTORY_H_

#include <vector>

#include <cyclone/core.h>

namespace siege_lab
{

// Copie figée d'un obstacle (position, orientation, taille)
struct GhostObstacle
{
  cyclone::Vector3 position;
  cyclone::Quaternion orientation;
  cyclone::Vector3 half_size;
};

struct GhostShot
{
  cyclone::Vector3 start;
  cyclone::Vector3 velocity;
  float radius = 0.28f;
  cyclone::Vector3 acceleration;
  int max_steps = 300;
  float dt = 1.0f / 60.0f;
};

struct GhostResult
{
  std::vector<cyclone::Vector3> points;  // départ + un point par pas
  bool hit = false;
  bool hit_ground = false;
  int hit_step = 0;
};

// Simule un corps Cyclone ISOLÉ jusqu'au premier vrai contact (énoncé M4).
// Ne touche jamais aux objets du jeu : il travaille sur des copies.
GhostResult PredictUntilContact(const GhostShot& _shot,
                                const std::vector<GhostObstacle>& _obstacles,
                                bool _with_ground);

}  // namespace siege_lab

#endif  // SIEGE_LAB_GHOST_TRAJECTORY_H_
