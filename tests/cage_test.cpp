#include <gtest/gtest.h>

#include "block.h"
#include "collision_event.h"
#include "level_builder.h"
#include "physics_test_helpers.h"
#include "projectile.h"

namespace siege_lab
{
namespace
{

using test::MakeShot;
using test::PhysicsFixture;

CollisionEvent EnterEvent(EntityId _a, EntityId _b, float _speed)
{
  return {CollisionPhase::kEnter, _a, _b, _speed};
}

TEST(Cage, BelowThresholdDoesNotBreak)
{
  // Prepare
  PhysicsFixture fixture;
  CageBlock* cage = fixture.Spawn<CageBlock>(3.6f, 0.65f, 0.0f);
  fixture.damage.AddCage(cage->GetId(), kCageBreakSpeed);

  // Run
  fixture.damage.OnCollision(EnterEvent(EntityId{1, 0}, cage->GetId(), 2.9f));

  // Check
  EXPECT_EQ(fixture.damage.TakeBrokenCount(), 0);
  EXPECT_TRUE(fixture.scene.GetPendingRemovals().empty());
}

TEST(Cage, AtOrAboveThresholdBreaks)
{
  // Prepare
  PhysicsFixture fixture;
  CageBlock* cage = fixture.Spawn<CageBlock>(3.6f, 0.65f, 0.0f);
  const EntityId cage_id = cage->GetId();
  fixture.damage.AddCage(cage_id, kCageBreakSpeed);

  // Run + Check : 1er choc à 3 m/s -> cassée et retirée plus tard
  fixture.damage.OnCollision(EnterEvent(EntityId{1, 0}, cage_id, 3.0f));
  EXPECT_EQ(fixture.damage.TakeBrokenCount(), 1);
  EXPECT_EQ(fixture.scene.GetPendingRemovals().size(), 1u);

  // Run + Check : un 2e choc ne casse rien de plus
  fixture.damage.OnCollision(EnterEvent(EntityId{1, 0}, cage_id, 5.0f));
  EXPECT_EQ(fixture.damage.TakeBrokenCount(), 0);
  EXPECT_EQ(fixture.scene.GetPendingRemovals().size(), 1u);

  // Check : destruction différée, puis plus rien dans la physique
  fixture.scene.FlushRemovals(fixture.world);
  EXPECT_EQ(fixture.scene.Get(cage_id), nullptr);
  EXPECT_FALSE(fixture.world.IsRegistered(cage_id));
}

TEST(Cage, HasOneColliderAndRemainsQuietAtRest)
{
  // Prepare : une cage fixe posée sur le sol, rien d'autre
  PhysicsFixture fixture;
  CageBlock* cage = fixture.Spawn<CageBlock>(3.6f, 0.65f, 0.0f);
  int contacts = 0;

  // Run : 10 s
  for (int step = 0; step < 600; ++step)
  {
    fixture.world.Step(test::kPhysicsDt);
    contacts += static_cast<int>(fixture.world.GetLastContacts().size());
  }

  // Check
  EXPECT_EQ(fixture.world.GetRegistrationCount(), 1);
  EXPECT_EQ(contacts, 0);
  EXPECT_NEAR(cage->GetBody().getPosition().x, 3.6f, 1e-5f);
}

// Compte les contacts entre deux entités pendant une simulation
struct ChainResult
{
  int projectile_pillar_contacts = 0;
  int projectile_cage_contacts = 0;
  int cage_breaks = 0;
};

ChainResult RunChainShot(PhysicsFixture& _fixture)
{
  const LevelEntities level = LevelBuilder::BuildReference(
      _fixture.scene, _fixture.world, _fixture.damage);
  _fixture.world.GetDispatcher().Subscribe(&_fixture.damage);
  StandardProjectile* ball =
      _fixture.Spawn<StandardProjectile>(-8.0f, 1.0f, 0.0f);
  ball->Fire(MakeShot(cyclone::Vector3(-8.0f, 1.0f, 0.0f), 0.0f, 26.0f,
                      16.0f));
  const EntityId ball_id = ball->GetId();
  ChainResult result;
  for (int step = 0; step < 360; ++step)
  {
    _fixture.world.Step(test::kPhysicsDt);
    for (const ContactSnapshot& contact : _fixture.world.GetLastContacts())
    {
      const bool has_ball =
          contact.entity_a == ball_id || contact.entity_b == ball_id;
      result.projectile_pillar_contacts +=
          has_ball && (contact.entity_a == level.pillar
                       || contact.entity_b == level.pillar);
      result.projectile_cage_contacts +=
          has_ball && (contact.entity_a == level.cage
                       || contact.entity_b == level.cage);
    }
    result.cage_breaks += _fixture.damage.TakeBrokenCount();
    _fixture.scene.FlushRemovals(_fixture.world);
  }
  return result;
}

TEST(Chain, FallingCubeBreaksCage)
{
  // Prepare + Run : le tir de l'énoncé (16 m/s, 26°) dans le pilier
  PhysicsFixture fixture;
  const ChainResult result = RunChainShot(fixture);

  // Check : la cage casse SANS jamais être touchée par le projectile
  EXPECT_GE(result.projectile_pillar_contacts, 1);
  EXPECT_EQ(result.projectile_cage_contacts, 0);
  EXPECT_EQ(result.cage_breaks, 1);
}

TEST(Chain, RepeatableAfterReset)
{
  // Run + Check : 3 parties de suite donnent le même résultat
  for (int run = 0; run < 3; ++run)
  {
    PhysicsFixture fixture;
    const ChainResult result = RunChainShot(fixture);
    EXPECT_EQ(result.cage_breaks, 1);
    EXPECT_EQ(result.projectile_cage_contacts, 0);
  }
}

TEST(Cage, DirectHitBreaksCage)
{
  // Prepare : un tir tendu droit dans la cage
  PhysicsFixture fixture;
  CageBlock* cage = fixture.Spawn<CageBlock>(3.6f, 0.65f, 0.0f);
  fixture.damage.AddCage(cage->GetId(), kCageBreakSpeed);
  fixture.world.GetDispatcher().Subscribe(&fixture.damage);
  HeavyProjectile* ball = fixture.Spawn<HeavyProjectile>(0.0f, 0.7f, 0.0f);
  ball->Fire(MakeShot(cyclone::Vector3(0.0f, 0.7f, 0.0f), 0.0f, 0.0f,
                      10.0f));

  // Run
  int breaks = 0;
  for (int step = 0; step < 120; ++step)
  {
    fixture.world.Step(test::kPhysicsDt);
    breaks += fixture.damage.TakeBrokenCount();
  }

  // Check
  EXPECT_EQ(breaks, 1);
}

}  // namespace
}  // namespace siege_lab
