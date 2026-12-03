#include <gtest/gtest.h>

#include <vector>

#include "ghost_trajectory.h"
#include "physics_test_helpers.h"
#include "projectile.h"

namespace siege_lab
{
namespace
{

GhostShot MakeGhost(cyclone::Vector3 _start, cyclone::Vector3 _velocity,
                    float _radius)
{
  GhostShot shot;
  shot.start = _start;
  shot.velocity = _velocity;
  shot.radius = _radius;
  shot.acceleration = cyclone::Vector3();
  shot.max_steps = 120;
  return shot;
}

TEST(Trajectory, StartsAtLauncher)
{
  // Prepare + Run
  const GhostResult result = PredictUntilContact(
      MakeGhost({-8.0f, 1.0f, 0.0f}, {10.0f, 5.0f, 0.0f}, 0.2f), {}, true);

  // Check
  ASSERT_FALSE(result.points.empty());
  EXPECT_NEAR(result.points.front().x, -8.0f, 1e-4f);
  EXPECT_NEAR(result.points.front().y, 1.0f, 1e-4f);
}

TEST(Trajectory, StopsAtFirstGroundContact)
{
  // Prepare : boule de 0.5 m qui descend à 1 m/s, sans gravité
  const GhostShot shot =
      MakeGhost({0.0f, 1.51f, 0.0f}, {0.0f, -1.0f, 0.0f}, 0.5f);

  // Run
  const GhostResult result = PredictUntilContact(shot, {}, true);

  // Check : premier contact au pas 61, et pas un point de plus
  EXPECT_TRUE(result.hit);
  EXPECT_EQ(result.hit_step, 61);
  EXPECT_EQ(result.points.size(), 62u);
  EXPECT_NEAR(result.points.back().y, 0.4933f, 0.005f);
}

TEST(Trajectory, DoesNotModifyPhysicsState)
{
  // Prepare : un vrai corps témoin dans le monde
  test::PhysicsFixture fixture;
  StandardProjectile* witness =
      fixture.Spawn<StandardProjectile>(-8.0f, 1.0f, 0.0f);
  witness->GetBody().setVelocity(cyclone::Vector3(12.0f, 5.0f, 0.0f));
  GhostShot shot = MakeGhost({-8.0f, 1.0f, 0.0f}, {12.0f, 5.0f, 0.0f}, 0.2f);
  shot.max_steps = 20;

  // Run
  const GhostResult result = PredictUntilContact(shot, {}, false);

  // Check : 21 points, le vrai corps n'a pas bougé
  EXPECT_EQ(result.points.size(), 21u);
  EXPECT_NEAR(witness->GetBody().getPosition().x, -8.0f, 1e-4f);
  EXPECT_NEAR(witness->GetBody().getVelocity().x, 12.0f, 1e-4f);
  EXPECT_EQ(fixture.world.GetRegistrationCount(), 1);
}

TEST(Trajectory, StopsAtNearestObstacle)
{
  // Prepare : une boîte fixe sur le chemin, le sol plus bas
  GhostObstacle box;
  box.position = cyclone::Vector3(0.0f, 1.0f, 0.0f);
  box.orientation = cyclone::Quaternion(1.0f, 0.0f, 0.0f, 0.0f);
  box.half_size = cyclone::Vector3(0.25f, 0.25f, 0.25f);
  const GhostShot shot =
      MakeGhost({-2.03f, 1.0f, 0.0f}, {3.0f, 0.0f, 0.0f}, 0.2f);

  // Run
  const GhostResult result = PredictUntilContact(shot, {box}, true);

  // Check : c'est la boîte qui arrête le fantôme, au pas 32
  EXPECT_TRUE(result.hit);
  EXPECT_FALSE(result.hit_ground);
  EXPECT_EQ(result.hit_step, 32);
  EXPECT_NEAR(result.points.back().x, -0.43f, 0.005f);
  EXPECT_LE(result.points.size(), 33u);
}

}  // namespace
}  // namespace siege_lab
