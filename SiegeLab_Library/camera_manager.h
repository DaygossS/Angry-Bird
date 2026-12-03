#ifndef SIEGE_LAB_CAMERA_MANAGER_H_
#define SIEGE_LAB_CAMERA_MANAGER_H_

#include <array>

#include "raylib.h"

#include "i_camera_controller.h"
#include "input_snapshot.h"

namespace siege_lab
{
class CameraManager
{
 public:
  static constexpr int kMaxCameras = 8;

  bool AddCamera(ICameraController* _controller);
  void NextCamera();
  void SetActive(ICameraController* _controller);

  void Update(const InputSnapshot& _input, float _dt);
  Camera3D GetCamera() const;
  bool HasActive() const;
  int GetCameraCount() const;

 private:
  std::array<ICameraController*, kMaxCameras> m_cameras{};
  int m_camera_count = 0;
  int m_active_index = 0;
  ICameraController* m_active = nullptr;
};

}  // namespace siege_lab

#endif  // SIEGE_LAB_CAMERA_MANAGER_H_
