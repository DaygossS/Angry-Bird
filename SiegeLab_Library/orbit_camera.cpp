#include "pch.h"
#include "orbit_camera.h"

#include "raymath.h"


namespace siege_lab
{

OrbitCamera::OrbitCamera(Vector3 _target, float _distance,
  float _speed_degrees)
  : m_target(_target),
  m_initial_distance(_distance),
  m_distance(_distance),
  m_speed_degrees(_speed_degrees)
{
}

void OrbitCamera::Update(const InputSnapshot& _input, float _dt)
{
  float new_yaw = m_yaw;
  float new_pitch = m_pitch;

  new_yaw += _input.orbit_axis_x * m_speed_degrees * _dt;
  new_pitch += _input.orbit_axis_y * m_speed_degrees * _dt;

  if(_input.orbit_drag_held)
  {
    new_yaw += _input.mouse_delta.x * m_mouse_sensitivity;
    new_pitch -= _input.mouse_delta.y * m_mouse_sensitivity;
  }

  SetAngles(new_yaw, new_pitch);
  SetDistance(m_distance - _input.wheel_move * m_zoom_step);
}

void OrbitCamera::Reset()
{
  SetAngles(m_initial_yaw, m_initial_pitch);
  SetDistance(m_initial_distance);
}

void OrbitCamera::SetStartAngles(float _yaw_degrees, float _pitch_degrees)
{
  // On retient les angles de départ (pour Reset) et on les applique.
  m_initial_yaw = _yaw_degrees;
  m_initial_pitch = _pitch_degrees;
  SetAngles(_yaw_degrees, _pitch_degrees);
}

void OrbitCamera::SetAngles(float _yaw_degrees, float _pitch_degrees)
{
  m_yaw = _yaw_degrees;
  m_pitch = Clamp(_pitch_degrees, m_min_pitch, m_max_pitch);
}

void OrbitCamera::SetDistance(float _distance)
{
  m_distance = Clamp(_distance, m_min_distance, m_max_distance);
}

void OrbitCamera::SetPitchLimits(float _min_degrees, float _max_degrees)
{
  m_min_pitch = _min_degrees;
  m_max_pitch = _max_degrees;
}

void OrbitCamera::SetDistanceLimits(float _min_distance,
  float _max_distance)
{
  m_min_distance = _min_distance;
  m_max_distance = _max_distance;
}

void OrbitCamera::SetMouseSensitivity(float _degrees_per_pixel)
{
  m_mouse_sensitivity = _degrees_per_pixel;
}

float OrbitCamera::GetYaw() const
{
  return m_yaw;
}

float OrbitCamera::GetPitch() const
{
  return m_pitch;
}

float OrbitCamera::GetDistance() const
{
  return m_distance;
}

Vector3 OrbitCamera::GetTarget() const
{
  return m_target;
}

Vector3 OrbitCamera::GetPosition() const
{
  const float yaw_radians = m_yaw * DEG2RAD;
  const float pitch_radians = m_pitch * DEG2RAD;
  const float height = m_distance * sinf(pitch_radians);
  const float horizontal = m_distance * cosf(pitch_radians);
  const float offset_x = horizontal * sinf(yaw_radians);
  const float offset_z = horizontal * cosf(yaw_radians);

  return Vector3{ m_target.x + offset_x,
               m_target.y + height,
               m_target.z + offset_z };
}

}  // namespace siege_lab
