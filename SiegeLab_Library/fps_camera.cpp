#include "pch.h"
#include "fps_camera.h"

#include "raymath.h"

#include "camera_utils.h"

namespace siege_lab
{

FpsCamera::FpsCamera(float _back_distance, float _height)
  : m_back_distance(_back_distance), m_height(_height)
{
}

void FpsCamera::Update(const InputSnapshot& _input, float _dt)
{

}

Camera3D FpsCamera::GetCamera() const
{
  return MakePerspectiveCamera(GetPosition(), GetTarget());
}

void FpsCamera::Reset()
{
  m_direction = { 1.0f, 0.0f, 0.0f };
}

void FpsCamera::SetFollowTarget(Vector3 _position, Vector3 _velocity)
{
  m_follow_position = _position;
  if(Vector3Length(_velocity) > 0.f)
  {
    m_direction = Vector3Normalize(_velocity);
  }
}

Vector3 FpsCamera::GetPosition() const
{
  const Vector3 back_offset = Vector3Scale(m_direction, m_back_distance);
  const Vector3 height_offset = {0.0f, m_height, 0.0f};
    const Vector3 behind = Vector3Subtract(m_follow_position, back_offset);
  return Vector3Add(behind, height_offset);
}

Vector3 FpsCamera::GetTarget() const
{
  return m_follow_position;
}

}  // namespace siege_lab
