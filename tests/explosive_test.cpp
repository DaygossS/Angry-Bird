#include <gtest/gtest.h>

#include "block.h"
#include "explosion_system.h"
#include "physics_test_helpers.h"
#include "projectile.h"

namespace siege_lab
{
namespace
{

using test::MakeShot;
using test::PhysicsFixture;

// Tir dans un pilier, avec ou sans projectile explosif
struct BlastResult
{
  int detonations = 0;
  float pillar_moved = 0.0f;
};

template <typename T>
BlastResult ShootPillar()
{
  PhysicsFixture fixture;
  ExplosionSystem explosions(&fixture.scene);
  fixture.world.GetDispatcher().Subscribe(&explosions);
  PillarBlock* pillar = fixture.Spawn<PillarBlock>(0.0f, 1.5f, 0.0f);
  T* ball = fixture.Spawn<T>(-3.0f, 1.0f, 0.0f);
  ball->Fire(MakeShot(cyclone::Vector3(-3.0f, 1.0f, 0.0f), 0.0f, 0.0f,
                      12.0f));
  if (ball->IsExplosive())
  {
    explosions.Arm(ball->GetId());
  }
  for (int step = 0; step < 240; ++step)
  {
    explosions.ApplyForces(test::kPhysicsDt);
    fixture.world.Step(test::kPhysicsDt);
    explosions.Update(test::kPhysicsDt);
    for (const EntityId id : fixture.scene.GetPendingRemovals())
    {
      explosions.ForgetBody(&fixture.scene.Get(id)->GetBody());
    }
    fixture.scene.FlushRemovals(fixture.world);
  }
  BlastResult result;
  result.detonations = explosions.GetDetonationCount();
  result.pillar_moved = static_cast<float>(
      (pillar->GetBody().getPosition() - cyclone::Vector3(0, 1.5f, 0))
          .magnitude());
  return result;
}

TEST(SiegeLab, StandardShotNeverExplodes)
{
  const BlastResult result = ShootPillar<StandardProjectile>();
  EXPECT_EQ(result.detonations, 0);
}

TEST(SiegeLab, ExplosiveShotDetonatesExactlyOnce)
{
  const BlastResult result = ShootPillar<ExplosiveProjectile>();
  EXPECT_EQ(result.detonations, 1);
  EXPECT_GT(result.pillar_moved, 0.5f);
}

}  // namespace
}  // namespace siege_lab
