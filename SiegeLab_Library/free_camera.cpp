#include "pch.h"
#include "free_camera.h"

#include "raymath.h"

#include "camera_utils.h"

namespace siege_lab
{

FreeCamera::FreeCamera(Vector3 _position, float _yaw_degrees,
  float _pitch_degrees, float _move_speed)
  : m_initial_position(_position),
  m_position(_position),
  m_initial_yaw(_yaw_degrees),
  m_yaw(_yaw_degrees),
  m_initial_pitch(_pitch_degrees),
  m_pitch(_pitch_degrees),
  m_move_speed(_move_speed)
{
}

void FreeCamera::Update(const InputSnapshot& _input, float _dt)
{
  float new_pitch = m_pitch;
  float new_yaw = m_yaw;

  new_yaw += _input.move_up * m_move_speed * _dt;
  new_pitch += _input.move_right * m_move_speed * _dt;

  if(_input.orbit_drag_held)
  {
    new_yaw += _input.mouse_delta.x * m_mouse_sensitivity;
    new_pitch -= _input.mouse_delta.y * m_mouse_sensitivity;
    GetForward()* _input.move_forward * m_move_speed* _dt;
    //_input.move_right = Vector3CrossProduct(_input.move_forward, _input.move_up);
  }

  // TODO : pareil sur le côté (move_right) et en hauteur (move_up).
  // Indice : le vecteur « droite » = produit vectoriel de forward et du
  // haut (0, 1, 0) -> Vector3CrossProduct() dans raymath.h.
}

Camera3D FreeCamera::GetCamera() const
{
  return MakePerspectiveCamera(m_position,
    Vector3Add(m_position, GetForward()));
}

void FreeCamera::Reset()
{
  m_position = m_initial_position;
  m_yaw = m_initial_yaw;
  m_pitch = m_initial_pitch;
}

void FreeCamera::SetMouseSensitivity(float _degrees_per_pixel)
{
  m_mouse_sensitivity = _degrees_per_pixel;
}

Vector3 FreeCamera::GetPosition() const
{
  return m_position;
}

Vector3 FreeCamera::GetForward() const
{
  const float yaw_radians = m_yaw * DEG2RAD;
  const float pitch_radians = m_pitch * DEG2RAD;
  Vector3 direction = { pitch_radians, 0 , yaw_radians };

  return direction;
}

}  // namespace siege_lab
