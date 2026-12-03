#include <gtest/gtest.h>

#include <vector>

#include "block.h"
#include "collision_event.h"
#include "collision_events.h"
#include "physics_test_helpers.h"
#include "projectile.h"

namespace siege_lab
{
namespace
{

using test::PhysicsFixture;

// Listener espion : garde tous les événements reçus
class EventRecorder : public ICollisionListener
{
 public:
  void OnCollision(const CollisionEvent& _event) override
  {
    events.push_back(_event);
  }

  std::vector<CollisionEvent> events;
};

TEST(PhysicsWorld, RegistersAndUnregisters)
{
  // Prepare
  PhysicsFixture fixture;
  PillarBlock* pillar = fixture.Spawn<PillarBlock>(0.0f, 1.5f, 0.0f);
  fixture.Spawn<StandardProjectile>(-3.0f, 1.0f, 0.0f);

  // Run + Check
  EXPECT_EQ(fixture.world.GetRegistrationCount(), 2);
  fixture.world.UnregisterObject(pillar->GetId());
  EXPECT_EQ(fixture.world.GetRegistrationCount(), 1);
  EXPECT_FALSE(fixture.world.IsRegistered(pillar->GetId()));
}

TEST(PhysicsWorld, OneStepPerCall)
{
  // Prepare
  PhysicsFixture fixture;
  fixture.Spawn<StandardProjectile>(0.0f, 10.0f, 0.0f);

  // Run
  fixture.Run(5);

  // Check
  EXPECT_EQ(fixture.world.GetStepCount(), 5);
}

TEST(PhysicsWorld, RestingTowerEmitsNoEventsAfterSettling)
{
  // Prepare
  PhysicsFixture fixture;
  fixture.Spawn<PillarBlock>(0.0f, 1.5f, 0.0f);
  fixture.Spawn<CubeBlock>(0.0f, 3.5f, 0.0f);
  EventRecorder recorder;
  fixture.world.GetDispatcher().Subscribe(&recorder);
  fixture.Run(120);
  recorder.events.clear();

  // Run : 5 s de plus au repos
  fixture.Run(300);

  // Check : silence complet
  EXPECT_TRUE(recorder.events.empty());
}

TEST(PhysicsWorld, ImpactProducesOneEnterEvent)
{
  // Prepare : une balle qui tombe sur le sol à environ 6 m/s
  PhysicsFixture fixture;
  StandardProjectile* ball =
      fixture.Spawn<StandardProjectile>(0.0f, 2.3f, 0.0f);
  EventRecorder recorder;
  fixture.world.GetDispatcher().Subscribe(&recorder);

  // Run
  fixture.Run(120);

  // Check : le 1er Enter est le vrai choc (~6 m/s) ; un petit rebond peut
  // en donner un 2e, plus doux
  std::vector<float> enter_speeds;
  for (const CollisionEvent& event : recorder.events)
  {
    if (event.phase == CollisionPhase::kEnter
        && (event.entity_a == ball->GetId()
            || event.entity_b == ball->GetId()))
    {
      enter_speeds.push_back(event.impact_speed);
    }
  }
  ASSERT_GE(enter_speeds.size(), 1u);
  EXPECT_LE(enter_speeds.size(), 2u);
  EXPECT_GT(enter_speeds.front(), 4.0f);
}

TEST(PhysicsWorld, UnsubscribedListenerReceivesNothing)
{
  // Prepare
  PhysicsFixture fixture;
  fixture.Spawn<StandardProjectile>(0.0f, 2.3f, 0.0f);
  EventRecorder recorder;
  const int token = fixture.world.GetDispatcher().Subscribe(&recorder);

  // Run
  fixture.world.GetDispatcher().Unsubscribe(token);
  fixture.Run(120);

  // Check
  EXPECT_TRUE(recorder.events.empty());
  EXPECT_EQ(fixture.world.GetDispatcher().GetListenerCount(), 0);
}

}  // namespace
}  // namespace siege_lab
