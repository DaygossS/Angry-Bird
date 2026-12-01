#include "pch.h"
#include "camera_manager.h"
//merge Camera reussi
namespace siege_lab
{

void CameraManager::SetActive(ICameraController* _controller)
{
  m_active = _controller;
}

void CameraManager::Update(const InputSnapshot& _input, float _dt)
{
  if (HasActive())
    m_active->Update(_input, _dt);
}

Camera3D CameraManager::GetCamera() const
{
  if (HasActive())
    return m_active->GetCamera();

  return Camera3D{};
}

bool CameraManager::HasActive() const
{
  return m_active != nullptr;
}

}  // namespace siege_lab
