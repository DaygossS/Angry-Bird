#include "pch.h"
#include "i_camera_controller.h"

namespace siege_lab
{

Camera3D ICameraController::GetCamera() const
{
  Camera3D camera = {};
  // GetPosition() et GetTarget() sont virtuelles : c'est la version de la
  // caméra fille qui est appelée (polymorphisme).
  camera.position = GetPosition();
  camera.target = GetTarget();
  camera.up = {0.0f, 1.0f, 0.0f};
  camera.fovy = m_fovy;
  camera.projection = m_projection;
  return camera;
}

void ICameraController::SetOrthographic(float _visible_height)
{
  m_projection = CAMERA_ORTHOGRAPHIC;
  m_fovy = _visible_height;
}

}  // namespace siege_lab
