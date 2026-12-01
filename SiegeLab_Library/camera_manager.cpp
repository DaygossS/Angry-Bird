#include "pch.h"
#include "camera_manager.h"

namespace siege_lab
{

bool CameraManager::AddCamera(ICameraController* _controller)
{
  if (m_camera_count >= kMaxCameras)
  {
    return false;
  }
  m_cameras[static_cast<std::size_t>(m_camera_count)] = _controller;
  ++m_camera_count;
  if (!HasActive())
  {
    m_active_index = 0;
    m_active = _controller;
  }
  return true;
}

void CameraManager::NextCamera()
{
  if (m_camera_count == 0)
  {
    return;
  }
  // Le modulo (%) fait « reboucler » : avec 5 caméras, l'index 4 + 1 = 5
  // devient 5 % 5 = 0, donc on revient à la première.
  m_active_index = (m_active_index + 1) % m_camera_count;
  m_active = m_cameras[static_cast<std::size_t>(m_active_index)];
}

void CameraManager::SetActive(ICameraController* _controller)
{
  m_active = _controller;
}

void CameraManager::Update(const InputSnapshot& _input, float _dt)
{
  if (_input.next_camera_pressed)
  {
    NextCamera();
  }
  if (HasActive())
  {
    m_active->Update(_input, _dt);
  }
}

Camera3D CameraManager::GetCamera() const
{
  if (HasActive())
  {
    return m_active->GetCamera();
  }
  return Camera3D{};
}

bool CameraManager::HasActive() const
{
  return m_active != nullptr;
}

int CameraManager::GetCameraCount() const
{
  return m_camera_count;
}

}  // namespace siege_lab
