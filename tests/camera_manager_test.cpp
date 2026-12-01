#include <gtest/gtest.h>

#include "raylib.h"

#include "camera_manager.h"
#include "i_camera_controller.h"
#include "input_snapshot.h"
#include "orbit_camera.h"
#include "test_helpers.h"

namespace siege_lab
{
namespace
{

using test::ExpectVector3Near;
using test::kPositionTolerance;

// Fausse caméra : toujours en _position, regarde l'origine.
class FakeCameraController : public ICameraController
{
 public:
  explicit FakeCameraController(Vector3 _position = {5.0f, 2.0f, 5.0f})
      : m_position(_position)
  {
  }
  void Update(const InputSnapshot&, float) override {}
  void Reset() override {}
  Vector3 GetPosition() const override { return m_position; }
  Vector3 GetTarget() const override { return {0.0f, 0.0f, 0.0f}; }

 private:
  Vector3 m_position;
};

// Fausse caméra « espion » : compte combien de fois Update() est appelée.
class SpyCameraController : public FakeCameraController
{
 public:
  void Update(const InputSnapshot&, float) override { ++m_update_count; }
  int GetUpdateCount() const { return m_update_count; }

 private:
  int m_update_count = 0;
};

TEST(Camera, ManagerCanReplaceController)
{
  // Prepare
  OrbitCamera orbit({0.0f, 0.0f, 0.0f}, 10.0f, 90.0f);
  FakeCameraController fake;
  CameraManager manager;
  manager.SetActive(&orbit);
  // TODO (quand le Launcher de la branche S1 sera fusionné) : créer un
  // Launcher azimut 20°, élévation 30° et vérifier que sa direction vaut
  // (0.8138, 0.5000, 0.2962) avant et après le changement de caméra.

  // Run
  manager.SetActive(&fake);
  const Camera3D camera = manager.GetCamera();

  // Check
  ExpectVector3Near(camera.position, {5.0f, 2.0f, 5.0f},
                    kPositionTolerance);
}

// Test bonus (pas dans l'énoncé).
TEST(Camera, ManagerForwardsUpdateToActiveController)
{
  // Prepare
  SpyCameraController active;
  SpyCameraController inactive;
  CameraManager manager;
  manager.SetActive(&active);

  // Run
  manager.Update(InputSnapshot{}, 1.0f / 60.0f);
  manager.Update(InputSnapshot{}, 1.0f / 60.0f);

  // Check : seule la caméra active reçoit les Update()
  EXPECT_EQ(active.GetUpdateCount(), 2);
  EXPECT_EQ(inactive.GetUpdateCount(), 0);
}

// Test bonus : le tableau de caméras et la touche « caméra suivante ».
TEST(Camera, ManagerCyclesThroughCameraTable)
{
  // Prepare : 3 caméras à des positions différentes
  FakeCameraController first({1.0f, 0.0f, 0.0f});
  FakeCameraController second({2.0f, 0.0f, 0.0f});
  FakeCameraController third({3.0f, 0.0f, 0.0f});
  CameraManager manager;
  manager.AddCamera(&first);
  manager.AddCamera(&second);
  manager.AddCamera(&third);
  InputSnapshot next;
  next.next_camera_pressed = true;

  // Run + Check : la 1re ajoutée est active, puis 2e, 3e, et retour à 1re
  EXPECT_EQ(manager.GetCameraCount(), 3);
  EXPECT_FLOAT_EQ(manager.GetCamera().position.x, 1.0f);
  manager.Update(next, 1.0f / 60.0f);
  EXPECT_FLOAT_EQ(manager.GetCamera().position.x, 2.0f);
  manager.Update(next, 1.0f / 60.0f);
  EXPECT_FLOAT_EQ(manager.GetCamera().position.x, 3.0f);
  manager.Update(next, 1.0f / 60.0f);
  EXPECT_FLOAT_EQ(manager.GetCamera().position.x, 1.0f);
}

}  // namespace
}  // namespace siege_lab
