#ifndef SIEGE_LAB_I_CAMERA_CONTROLLER_H_
#define SIEGE_LAB_I_CAMERA_CONTROLLER_H_

#include "raylib.h"

#include "input_snapshot.h"

namespace siege_lab
{
class ICameraController
{
 public:
  virtual ~ICameraController() = default;

  virtual void Update(const InputSnapshot& _input, float _dt) = 0;
  virtual void Reset() = 0;
  virtual Vector3 GetPosition() const = 0;
  virtual Vector3 GetTarget() const = 0;

  Camera3D GetCamera() const;

 protected:
  void SetOrthographic(float _visible_height);

 private:
  int m_projection = CAMERA_PERSPECTIVE;
  float m_fovy = 45.0f;
};

}  // namespace siege_lab

#endif  // SIEGE_LAB_I_CAMERA_CONTROLLER_H_
