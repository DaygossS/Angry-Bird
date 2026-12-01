#ifndef SIEGE_LAB_FREE_CAMERA_H_
#define SIEGE_LAB_FREE_CAMERA_H_

#include "raylib.h"

#include "i_camera_controller.h"
#include "input_snapshot.h"

namespace siege_lab
{

class FreeCamera : public ICameraController
{
 public:
  FreeCamera(Vector3 _position, float _yaw_degrees, float _pitch_degrees,
             float _move_speed);

  void Update(const InputSnapshot& _input, float _dt) override;
  void Reset() override;

  void SetMouseSensitivity(float _degrees_per_pixel);

  void SetAcceleration(float _acceleration, float _max_speed);

  Vector3 GetPosition() const override;
  Vector3 GetTarget() const override;
  Vector3 GetForward() const;
  Vector3 GetRight() const;
  float GetCurrentSpeed() const;

 private:
  // Les deux moitiés de Update(), pour garder des fonctions courtes.
  void ApplyMouseLook(const InputSnapshot& _input);
  void ApplyMovement(const InputSnapshot& _input, float _dt);
  // Accélère si l'on bouge, revient à la vitesse de départ sinon.
  void UpdateSpeed(bool _is_moving, float _dt);

  Vector3 m_initial_position;
  Vector3 m_position;
  float m_initial_yaw;
  float m_yaw;
  float m_initial_pitch;
  float m_pitch;
  float m_move_speed;            // vitesse de départ, en m/s
  float m_current_speed;         // vitesse actuelle, en m/s
  float m_max_speed;             // vitesse plafond, en m/s
  float m_acceleration = 0.0f;   // en m/s² (0 = pas d'accélération)
  float m_mouse_sensitivity = 0.25f;
  float m_min_pitch = -89.0f;
  float m_max_pitch = 89.0f;
};

}  // namespace siege_lab

#endif  // SIEGE_LAB_FREE_CAMERA_H_
