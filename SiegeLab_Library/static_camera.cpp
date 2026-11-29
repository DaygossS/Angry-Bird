#include "pch.h"
#include "static_camera.h"

#include "camera_utils.h"

namespace siege_lab
{

StaticCamera::StaticCamera(
  Vector3 _position, Vector3 _target, StaticProjection _projection)
  : m_position(_position), m_target(_target), m_projection(_projection)
{
}

void StaticCamera::Update(const InputSnapshot& _input, float _dt)
{

}

Camera3D StaticCamera::GetCamera() const
{
  return m_projection == StaticProjection::kOrthographic ?
    MakeOrthographicCamera(m_position, m_target) :
    MakePerspectiveCamera(m_position, m_target);
}

void StaticCamera::Reset()
{

}

}
