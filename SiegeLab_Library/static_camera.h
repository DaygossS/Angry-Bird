#ifndef SIEGE_LAB_STATIC_CAMERA_H_
#define SIEGE_LAB_STATIC_CAMERA_H_

#include "raylib.h"

#include "i_camera_controller.h"
#include "input_snapshot.h"

namespace siege_lab
{

enum class StaticProjection
{
  kPerspective,
  kOrthographic
};

class StaticCamera : public ICameraController
{
 public:
  StaticCamera(
      Vector3 _position, Vector3 _target, StaticProjection _projection);

  void Update(const InputSnapshot& _input, float _dt) override;
  void Reset() override;
  Vector3 GetPosition() const override;
  Vector3 GetTarget() const override;

 private:
  Vector3 m_position;
  Vector3 m_target;
};

}  // namespace siege_lab

#endif  // SIEGE_LAB_STATIC_CAMERA_H_
