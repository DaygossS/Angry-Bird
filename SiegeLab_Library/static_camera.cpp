#include "pch.h"
#include "static_camera.h"

namespace siege_lab
{
namespace
{
constexpr float kOrthographicHeight = 20.0f;
}  // namespace

StaticCamera::StaticCamera(
    Vector3 _position, Vector3 _target, StaticProjection _projection)
    : m_position(_position), m_target(_target)
{
  if (_projection == StaticProjection::kOrthographic)
  {
    SetOrthographic(kOrthographicHeight);
  }
}

void StaticCamera::Update(const InputSnapshot& _input, float _dt)
{
}

void StaticCamera::Reset()
{
}

Vector3 StaticCamera::GetPosition() const
{
  return m_position;
}

Vector3 StaticCamera::GetTarget() const
{
  return m_target;
}

}  // namespace siege_lab
