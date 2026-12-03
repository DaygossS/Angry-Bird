#include <gtest/gtest.h>

#include <algorithm>
#include <cmath>

#include "block.h"
#include "physics_test_helpers.h"
#include "projectile.h"

namespace siege_lab
{
namespace
{

using test::MakeShot;
using test::PhysicsFixture;

// Angle (en degrés) entre l'axe vertical du bloc et la verticale
float TiltDegrees(const cyclone::RigidBody& _body)
{
  const cyclone::Vector3 up =
      _body.getTransform().transformDirection(cyclone::Vector3(0, 1, 0));
  return std::acos(std::clamp(static_cast<float>(up.y), -1.0f, 1.0f))
         * 180.0f / 3.14159265f;
}

TEST(Entities, PillarCubeAndCageProfiles)
{
  // Prepare + Run
  PillarBlock pillar;
  CubeBlock cube;
  CageBlock cage;
  pillar.ConfigurePhysics(cyclone::Vector3(0.0f, 1.5f, 0.0f));
  cube.ConfigurePhysics(cyclone::Vector3(0.0f, 3.5f, 0.0f));
  cage.ConfigurePhysics(cyclone::Vector3(3.6f, 0.65f, 0.0f));

  // Check
  EXPECT_NEAR(pillar.GetMass(), 3.0f, 1e-4f);
  EXPECT_NEAR(pillar.GetHalfSize().y, 1.5f, 1e-4f);
  EXPECT_NEAR(cube.GetMass(), 1.5f, 1e-4f);
  EXPECT_NEAR(cube.GetHalfSize().x, 0.5f, 1e-4f);
  EXPECT_FLOAT_EQ(cage.GetBody().getInverseMass(), 0.0f);
  EXPECT_NEAR(cage.GetHalfSize().x, 0.35f, 1e-4f);
  EXPECT_NEAR(cage.GetHalfSize().y, 0.65f, 1e-4f);
}

TEST(Tower, RemainsStandingAtRest)
{
  // Prepare
  PhysicsFixture fixture;
  PillarBlock* pillar = fixture.Spawn<PillarBlock>(0.0f, 1.5f, 0.0f);
  CubeBlock* cube = fixture.Spawn<CubeBlock>(0.0f, 3.5f, 0.0f);

  // Run : 13 s sans projectile
  fixture.Run(780);

  // Check
  const cyclone::Vector3 pillar_pos = pillar->GetBody().getPosition();
  const cyclone::Vector3 cube_pos = cube->GetBody().getPosition();
  EXPECT_GT(cube_pos.y, pillar_pos.y);
  EXPECT_LE(std::abs(pillar_pos.x), 0.15f);
  EXPECT_LE(std::abs(cube_pos.x), 0.15f);
  EXPECT_LE(TiltDegrees(pillar->GetBody()), 5.0f);
  EXPECT_NEAR(pillar_pos.y, 1.5f, 0.10f);
  EXPECT_NEAR(cube_pos.y, 3.5f, 0.10f);
}

TEST(Tower, BoxesCollideWithEachOther)
{
  // Prepare : le cube tombe sur le pilier
  PhysicsFixture fixture;
  PillarBlock* pillar = fixture.Spawn<PillarBlock>(0.0f, 1.5f, 0.0f);
  CubeBlock* cube = fixture.Spawn<CubeBlock>(0.0f, 4.5f, 0.0f);
  cube->GetBody().setVelocity(cyclone::Vector3(0.0f, -2.0f, 0.0f));

  // Run
  int box_contacts = 0;
  for (int step = 0; step < 120; ++step)
  {
    fixture.world.Step(test::kPhysicsDt);
    for (const ContactSnapshot& contact : fixture.world.GetLastContacts())
    {
      box_contacts += contact.entity_b == cube->GetId()
                      || contact.entity_a == cube->GetId();
    }
  }

  // Check : il reste au-dessus du pilier
  EXPECT_GT(box_contacts, 0);
  EXPECT_GE(cube->GetBody().getPosition().y
                - pillar->GetBody().getPosition().y,
            1.8f);
}

TEST(Tower, OffCenterHitProducesRotation)
{
  // Prepare : tir dans le bas du pilier
  PhysicsFixture fixture;
  PillarBlock* pillar = fixture.Spawn<PillarBlock>(0.0f, 1.5f, 0.0f);
  CubeBlock* cube = fixture.Spawn<CubeBlock>(0.0f, 3.5f, 0.0f);
  StandardProjectile* ball =
      fixture.Spawn<StandardProjectile>(-8.0f, 1.1f, 0.0f);
  ShotSettings shot;
  shot.origin = cyclone::Vector3(-8.0f, 1.1f, 0.0f);
  shot.direction = cyclone::Vector3(16.0f, 1.5f, 0.0f).unit();
  shot.speed = cyclone::Vector3(16.0f, 1.5f, 0.0f).magnitude();
  ball->Fire(shot);

  // Run : jusqu'à 10 s
  float max_tilt = 0.0f;
  for (int step = 0; step < 600; ++step)
  {
    fixture.world.Step(test::kPhysicsDt);
    max_tilt = std::max(max_tilt, TiltDegrees(pillar->GetBody()));
  }

  // Check : le pilier bascule et le cube tombe
  EXPECT_GE(max_tilt, 15.0f);
  EXPECT_LE(cube->GetBody().getPosition().y, 1.0f);
}

}  // namespace
}  // namespace siege_lab
