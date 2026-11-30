#include "pch.h"
#include "free_camera.h"

#include "raymath.h"

#include "camera_utils.h"

namespace siege_lab
{

namespace
{
constexpr Vector3 kWorldUp = {0.0f, 1.0f, 0.0f};
}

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
  ApplyMouseLook(_input);
  ApplyMovement(_input, _dt);
}

void FreeCamera::ApplyMouseLook(const InputSnapshot& _input)
{
  if (!_input.orbit_drag_held)
  {
    return;
  }
  m_yaw += _input.mouse_delta.x * m_mouse_sensitivity;

  const float new_pitch =
      m_pitch - _input.mouse_delta.y * m_mouse_sensitivity;

  m_pitch = Clamp(new_pitch, m_min_pitch, m_max_pitch);
}

void FreeCamera::ApplyMovement(const InputSnapshot& _input, float _dt)
{
  const Vector3 forward_part =
      Vector3Scale(GetForward(), _input.move_forward);
  const Vector3 right_part = Vector3Scale(GetRight(), _input.move_right);
  const Vector3 up_part = Vector3Scale(kWorldUp, _input.move_up);

  const Vector3 direction =
      Vector3Add(Vector3Add(forward_part, right_part), up_part);
 
  const Vector3 step = Vector3Scale(direction, m_move_speed * _dt);

  m_position = Vector3Add(m_position, step);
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
  const float horizontal = cosf(pitch_radians);
  return Vector3{horizontal * cosf(yaw_radians),
                 sinf(pitch_radians),
                 horizontal * sinf(yaw_radians)};
}

Vector3 FreeCamera::GetRight() const
{
  return Vector3Normalize(Vector3CrossProduct(GetForward(), kWorldUp));
}

}  // namespace siege_lab
