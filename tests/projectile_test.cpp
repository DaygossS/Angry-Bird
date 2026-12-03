#include <gtest/gtest.h>

#include <concepts>

#include "block.h"
#include "physics_test_helpers.h"
#include "projectile.h"
#include "scene_objects.h"

namespace siege_lab
{
namespace
{

using test::kPhysicsDt;
using test::MakeShot;
using test::PhysicsFixture;

TEST(Entities, FactoryCreatesDerivedTypes)
{
  // Prepare
  SceneObjects scene;

  // Run
  const EntityId standard =
      scene.CreateEntity<StandardProjectile>(cyclone::Vector3());
  const EntityId heavy = scene.CreateEntity<HeavyProjectile>(
      cyclone::Vector3(1.0f, 0.0f, 0.0f));

  // Check
  EXPECT_NE(standard, heavy);
  EXPECT_EQ(scene.GetCount(), 2);
  ASSERT_NE(scene.Get(standard), nullptr);
  ASSERT_NE(scene.Get(heavy), nullptr);
}

TEST(Entities, ProjectileProfilesAreDistinct)
{
  // Prepare
  StandardProjectile standard;
  HeavyProjectile heavy;

  // Run
  standard.ConfigurePhysics(cyclone::Vector3());
  heavy.ConfigurePhysics(cyclone::Vector3());

  // Check
  EXPECT_NEAR(standard.GetMass(), 1.0f, 1e-4f);
  EXPECT_NEAR(standard.GetRadius(), 0.28f, 1e-4f);
  EXPECT_NEAR(heavy.GetMass(), 2.0f, 1e-4f);
  EXPECT_NEAR(heavy.GetRadius(), 0.36f, 1e-4f);
}

template <typename T>
concept CanCreate = requires(SceneObjects& _scene) {
  _scene.CreateEntity<T>(cyclone::Vector3());
};

TEST(Entities, ConstrainedFactoryRejectsUnrelatedTypes)
{
  static_assert(CanCreate<StandardProjectile>);
  static_assert(!CanCreate<int>);
  SceneObjects scene;
  EXPECT_TRUE(scene.CreateEntity<StandardProjectile>(cyclone::Vector3())
                  .IsValid());
}

TEST(Projectile, InitialVelocityMatchesAim)
{
  // Prepare
  StandardProjectile projectile;
  projectile.ConfigurePhysics(cyclone::Vector3());

  // Run
  projectile.Fire(MakeShot(cyclone::Vector3(-8.0f, 1.0f, 0.0f), 0.0f,
                           30.0f, 20.0f));

  // Check
  const cyclone::Vector3 velocity = projectile.GetBody().getVelocity();
  EXPECT_NEAR(velocity.x, 17.3205f, 1e-3f);
  EXPECT_NEAR(velocity.y, 10.0f, 1e-3f);
  EXPECT_NEAR(velocity.z, 0.0f, 1e-3f);
}

TEST(Projectile, FallsUnderGravity)
{
  // Prepare : sans sol, sans amortissement, sans sommeil
  StandardProjectile projectile;
  projectile.ConfigurePhysics(cyclone::Vector3(0.0f, 20.0f, 0.0f));
  projectile.GetBody().setDamping(1.0f, 1.0f);
  projectile.GetBody().setCanSleep(false);

  // Run : 1 s
  for (int step = 0; step < 60; ++step)
  {
    projectile.GetBody().integrate(kPhysicsDt);
  }

  // Check
  EXPECT_NEAR(projectile.GetBody().getVelocity().y, -9.81f, 0.05f);
  EXPECT_NEAR(projectile.GetBody().getPosition().y, 15.01f, 0.10f);
}

TEST(Projectile, DoesNotCrossGround)
{
  // Prepare : une sphère de 0.5 m lâchée à 3 m
  PhysicsFixture fixture;
  StandardProjectile* ball =
      fixture.Spawn<StandardProjectile>(0.0f, 3.0f, 0.0f);
  ball->GetBody().setCanSleep(false);

  // Run : 3 s
  int ground_contacts = 0;
  for (int step = 0; step < 180; ++step)
  {
    fixture.world.Step(kPhysicsDt);
    ground_contacts +=
        static_cast<int>(fixture.world.GetLastContacts().size());
  }

  // Check : posée sur le sol (centre au rayon), jamais à travers
  EXPECT_GT(ground_contacts, 0);
  EXPECT_NEAR(ball->GetBody().getPosition().y, ball->GetRadius(), 0.1f);
}

}  // namespace
}  // namespace siege_lab
