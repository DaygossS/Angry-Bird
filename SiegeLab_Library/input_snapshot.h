#ifndef SIEGE_LAB_INPUT_SNAPSHOT_H_
#define SIEGE_LAB_INPUT_SNAPSHOT_H_

#include "raylib.h"

namespace siege_lab
{

// Touches maintenues du lanceur, remplies par InputController::capture()
enum class E_Keys
{
  A = 0,
  D,
  W,
  S,
  Q,
  E,
  One,
  Two,
  Three,
  Space,
  Count
};

struct InputSnapshot
{
  bool keys[static_cast<int>(E_Keys::Count)] = {};

  bool orbit_drag_held = false;
  Vector2 mouse_delta = {0.0f, 0.0f};
  float wheel_move = 0.0f;
  float orbit_axis_x = 0.0f;
  float orbit_axis_y = 0.0f;
  float move_forward = 0.0f;
  float move_right = 0.0f;
  float move_up = 0.0f;
  bool next_camera_pressed = false;

  bool start_pressed = false;
  bool restart_pressed = false;
  bool fire_pressed = false;
};

}  // namespace siege_lab

#endif  // SIEGE_LAB_INPUT_SNAPSHOT_H_
