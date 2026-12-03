#include <gtest/gtest.h>

#include <cmath>
#include <type_traits>

#include <cyclone/body.h>
#include <cyclone/core.h>
#include <cyclone/fgen.h>

namespace siege_lab
{
namespace
{

using cyclone::real;

constexpr real kDt = 1.0f / 60.0f;
constexpr real kForceTolerance = 1e-3f;
constexpr real kVelocityTolerance = 1e-3f;
constexpr real kAgeTolerance = 1e-6f;

// Corps prêt pour un test : pas de gravité, pas d'amortissement, ne dort
// pas. Une masse <= 0 donne un corps fixe (masse infinie).
void SetupBody(cyclone::RigidBody& _body, const cyclone::Vector3& _position,
               real _mass = 1.0f,
               const cyclone::Vector3& _velocity = cyclone::Vector3())
{
  if (_mass > 0.0f)
  {
    _body.setMass(_mass);
  }
  else
  {
    _body.setInverseMass(0.0f);
  }
  cyclone::Matrix3 inertia;
  inertia.setBlockInertiaTensor(cyclone::Vector3(0.5f, 0.5f, 0.5f),
                                _mass > 0.0f ? _mass : 1.0f);
  _body.setInertiaTensor(inertia);
  _body.setDamping(1.0f, 1.0f);
  _body.setAcceleration(cyclone::Vector3());
  _body.setPosition(_position);
  _body.setOrientation(1.0f, 0.0f, 0.0f, 0.0f);
  _body.setVelocity(_velocity);
  _body.setRotation(cyclone::Vector3());
  _body.setCanSleep(false);
  _body.setAwake(true);
  _body.calculateDerivedData();
  _body.clearAccumulators();
}

// Toutes les phases désactivées, détonation à l'origine, âge 0.
cyclone::Explosion MakeDisabledExplosion()
{
  cyclone::Explosion explosion;
  explosion.detonation = cyclone::Vector3(0.0f, 0.0f, 0.0f);
  explosion.implosionDuration = 0.0f;
  explosion.implosionForce = 0.0f;
  explosion.implosionMinRadius = 0.0f;
  explosion.implosionMaxRadius = 0.0f;
  explosion.concussionDuration = 0.0f;
  explosion.peakConcussionForce = 0.0f;
  explosion.shockwaveSpeed = 0.0f;
  explosion.shockwaveThickness = 0.0f;
  explosion.convectionDuration = 0.0f;
  explosion.peakConvectionForce = 0.0f;
  explosion.chimneyRadius = 0.0f;
  explosion.chimneyHeight = 0.0f;
  explosion.resetTime();
  return explosion;
}

cyclone::Explosion MakeImplosion()
{
  cyclone::Explosion explosion = MakeDisabledExplosion();
  explosion.implosionDuration = 0.5f;
  explosion.implosionMinRadius = 0.2f;
  explosion.implosionMaxRadius = 3.0f;
  explosion.implosionForce = 12.0f;
  return explosion;
}

cyclone::Explosion MakeShock(real _speed = 10.0f, real _thickness = 1.0f,
                             real _peak_force = 100.0f)
{
  cyclone::Explosion explosion = MakeDisabledExplosion();
  explosion.concussionDuration = 1.0f;
  explosion.shockwaveSpeed = _speed;
  explosion.shockwaveThickness = _thickness;
  explosion.peakConcussionForce = _peak_force;
  return explosion;
}

cyclone::Explosion MakeConvection()
{
  cyclone::Explosion explosion = MakeDisabledExplosion();
  explosion.convectionDuration = 2.0f;
  explosion.peakConvectionForce = 20.0f;
  explosion.chimneyRadius = 2.0f;
  explosion.chimneyHeight = 4.0f;
  return explosion;
}

void SetAge(cyclone::Explosion& _explosion, real _age)
{
  _explosion.resetTime();
  _explosion.advanceTime(_age);
}

// Force déduite du changement de vitesse sur UN pas : F = m * dv / dt.
cyclone::Vector3 MeasureForce(
    cyclone::Explosion& _explosion, const cyclone::Vector3& _position,
    real _mass = 1.0f,
    const cyclone::Vector3& _velocity = cyclone::Vector3())
{
  cyclone::RigidBody body;
  SetupBody(body, _position, _mass, _velocity);
  _explosion.updateForce(&body, kDt);
  body.integrate(kDt);
  const cyclone::Vector3 delta_v = body.getVelocity() - _velocity;
  return delta_v * (_mass / kDt);
}

void ExpectForce(const cyclone::Vector3& _force, real _x, real _y, real _z)
{
  EXPECT_NEAR(_force.x, _x, kForceTolerance);
  EXPECT_NEAR(_force.y, _y, kForceTolerance);
  EXPECT_NEAR(_force.z, _z, kForceTolerance);
}

TEST(Explosion, ConstructibleAndDeterministic)
{
  // Prepare
  static_assert(!std::is_abstract_v<cyclone::Explosion>);
  cyclone::Explosion first;
  cyclone::Explosion second;

  // Check : valeurs par défaut finies et valides
  EXPECT_TRUE(std::isfinite(first.detonation.x));
  EXPECT_LE(first.implosionMinRadius, first.implosionMaxRadius);
  EXPECT_GE(first.implosionMinRadius, 0.0f);
  EXPECT_GT(first.shockwaveSpeed, 0.0f);
  EXPECT_GT(first.shockwaveThickness, 0.0f);
  EXPECT_GT(first.chimneyRadius, 0.0f);
  EXPECT_GT(first.chimneyHeight, 0.0f);
  EXPECT_GE(first.shockwaveThickness, first.shockwaveSpeed * kDt);
  EXPECT_NEAR(first.elapsedTime(), 0.0f, kAgeTolerance);
  EXPECT_NEAR(second.elapsedTime(), 0.0f, kAgeTolerance);

  // Run : chaque explosion a sa propre horloge
  first.advanceTime(0.25f);
  second.advanceTime(0.40f);
  first.resetTime();

  // Check
  EXPECT_NEAR(first.elapsedTime(), 0.0f, kAgeTolerance);
  EXPECT_NEAR(second.elapsedTime(), 0.40f, kAgeTolerance);
}

TEST(Explosion, ImplosionPullsTowardCenter)
{
  // Prepare
  cyclone::Explosion explosion = MakeImplosion();
  cyclone::Explosion moved = MakeImplosion();
  moved.detonation = cyclone::Vector3(10.0f, 0.0f, 0.0f);

  // Run + Check
  ExpectForce(MeasureForce(explosion, {1.0f, 0.0f, 0.0f}), -12.0f, 0, 0);
  ExpectForce(MeasureForce(explosion, {-1.0f, 0.0f, 0.0f}), 12.0f, 0, 0);
  ExpectForce(MeasureForce(moved, {11.0f, 0.0f, 0.0f}), -12.0f, 0, 0);
}

TEST(Explosion, ImplosionRespectsRadiusTimeAndCenter)
{
  // Prepare
  cyclone::Explosion explosion = MakeImplosion();

  // Run + Check : rayons min/max inclus, centre exclu
  ExpectForce(MeasureForce(explosion, {0.1f, 0.0f, 0.0f}), 0, 0, 0);
  ExpectForce(MeasureForce(explosion, {3.1f, 0.0f, 0.0f}), 0, 0, 0);
  ExpectForce(MeasureForce(explosion, {0.0f, 0.0f, 0.0f}), 0, 0, 0);
  ExpectForce(MeasureForce(explosion, {0.2f, 0.0f, 0.0f}), -12.0f, 0, 0);
  ExpectForce(MeasureForce(explosion, {3.0f, 0.0f, 0.0f}), -12.0f, 0, 0);

  // Run + Check : la fin de phase est exclue
  SetAge(explosion, 0.5f);
  ExpectForce(MeasureForce(explosion, {1.0f, 0.0f, 0.0f}), 0, 0, 0);
}

TEST(Explosion, ShockFrontTravels)
{
  // Prepare
  cyclone::Explosion explosion = MakeShock();

  // Run + Check
  ExpectForce(MeasureForce(explosion, {2.5f, 0.0f, 0.0f}), 0, 0, 0);
  SetAge(explosion, 0.2f);
  ExpectForce(MeasureForce(explosion, {2.5f, 0.0f, 0.0f}), 80.0f, 0, 0);
  SetAge(explosion, 0.3f);
  ExpectForce(MeasureForce(explosion, {3.5f, 0.0f, 0.0f}), 70.0f, 0, 0);
}

TEST(Explosion, ShockProfilePlateauAndTapers)
{
  // Prepare
  cyclone::Explosion explosion = MakeShock();
  SetAge(explosion, 0.2f);
  const real distances[] = {0.5f, 1.0f, 1.5f, 2.0f, 2.5f,
                            3.0f, 3.5f, 4.0f, 4.5f};
  const real expected[] = {0.0f, 0.0f, 40.0f, 80.0f, 80.0f,
                           80.0f, 40.0f, 0.0f, 0.0f};

  // Run + Check
  for (int i = 0; i < 9; ++i)
  {
    ExpectForce(MeasureForce(explosion, {distances[i], 0.0f, 0.0f}),
                expected[i], 0, 0);
  }
}

TEST(Explosion, ShockFadesAndStops)
{
  // Prepare
  cyclone::Explosion explosion = MakeShock(0.1f, 4.0f, 100.0f);

  // Run + Check
  ExpectForce(MeasureForce(explosion, {1.0f, 0.0f, 0.0f}), 100.0f, 0, 0);
  SetAge(explosion, 0.5f);
  ExpectForce(MeasureForce(explosion, {1.0f, 0.0f, 0.0f}), 50.0f, 0, 0);
  SetAge(explosion, 1.0f);
  ExpectForce(MeasureForce(explosion, {1.0f, 0.0f, 0.0f}), 0, 0, 0);
}

TEST(Explosion, ShockRespondsToRadialVelocity)
{
  // Prepare
  cyclone::Explosion explosion = MakeShock();
  SetAge(explosion, 0.2f);
  const real velocities[] = {0.0f, 5.0f, -5.0f, 10.0f, 15.0f, -50.0f};
  const real expected[] = {80.0f, 40.0f, 120.0f, 0.0f, 0.0f, 240.0f};
  const cyclone::Vector3 position(2.5f, 0.0f, 0.0f);

  // Run + Check : vitesse le long de l'axe X
  for (int i = 0; i < 6; ++i)
  {
    const cyclone::Vector3 velocity(velocities[i], 0.0f, 0.0f);
    ExpectForce(MeasureForce(explosion, position, 1.0f, velocity),
                expected[i], 0, 0);
  }

  // Run + Check : une vitesse sur le côté ne change rien
  ExpectForce(MeasureForce(explosion, position, 1.0f, {0.0f, 5.0f, 0.0f}),
              80.0f, 0, 0);
}

TEST(Explosion, ConvectionActsOnlyInUpperCylinder)
{
  // Prepare
  cyclone::Explosion explosion = MakeConvection();

  // Run + Check : dans la cheminée (même au centre de la détonation)
  ExpectForce(MeasureForce(explosion, {0.0f, 1.0f, 0.0f}), 0, 20.0f, 0);
  ExpectForce(MeasureForce(explosion, {0.0f, 0.0f, 0.0f}), 0, 20.0f, 0);

  // Run + Check : hors de la cheminée
  ExpectForce(MeasureForce(explosion, {2.0f, 1.0f, 0.0f}), 0, 0, 0);
  ExpectForce(MeasureForce(explosion, {2.1f, 1.0f, 0.0f}), 0, 0, 0);
  ExpectForce(MeasureForce(explosion, {0.0f, -0.1f, 0.0f}), 0, 0, 0);
  ExpectForce(MeasureForce(explosion, {0.0f, 4.0f, 0.0f}), 0, 0, 0);
  ExpectForce(MeasureForce(explosion, {0.0f, 4.1f, 0.0f}), 0, 0, 0);
}

TEST(Explosion, ConvectionDecayAndPhaseOverlap)
{
  // Prepare + Run + Check : convection seule
  cyclone::Explosion convection = MakeConvection();
  ExpectForce(MeasureForce(convection, {0.0f, 1.0f, 0.0f}), 0, 20.0f, 0);
  ExpectForce(MeasureForce(convection, {1.0f, 1.0f, 0.0f}), 0, 10.0f, 0);
  SetAge(convection, 1.0f);
  ExpectForce(MeasureForce(convection, {0.0f, 1.0f, 0.0f}), 0, 10.0f, 0);
  SetAge(convection, 2.0f);
  ExpectForce(MeasureForce(convection, {0.0f, 1.0f, 0.0f}), 0, 0, 0);

  // Prepare : les trois phases ensemble
  cyclone::Explosion combined = MakeShock();
  combined.implosionDuration = 0.1f;
  combined.implosionMinRadius = 0.2f;
  combined.implosionMaxRadius = 3.0f;
  combined.implosionForce = 12.0f;
  combined.convectionDuration = 2.0f;
  combined.peakConvectionForce = 20.0f;
  combined.chimneyRadius = 2.0f;
  combined.chimneyHeight = 4.0f;
  SetAge(combined, 0.3f);

  // Run + Check : 40 N d'onde de choc + 18 N de convection
  ExpectForce(MeasureForce(combined, {0.0f, 1.5f, 0.0f}), 0, 58.0f, 0);
}

TEST(Explosion, SameForceProducesInverseMassResponse)
{
  // Prepare
  cyclone::Explosion explosion = MakeShock();
  SetAge(explosion, 0.2f);
  cyclone::RigidBody light;
  cyclone::RigidBody heavy;
  cyclone::RigidBody fixed;
  SetupBody(light, {2.5f, 0.0f, 0.0f}, 1.0f);
  SetupBody(heavy, {2.5f, 0.0f, 0.0f}, 2.0f);
  SetupBody(fixed, {2.5f, 0.0f, 0.0f}, 0.0f);

  // Run
  for (cyclone::RigidBody* body : {&light, &heavy, &fixed})
  {
    explosion.updateForce(body, kDt);
    body->integrate(kDt);
  }

  // Check : même force, deux fois moins de vitesse pour deux fois la masse
  EXPECT_NEAR(light.getVelocity().x, 1.333333f, kVelocityTolerance);
  EXPECT_NEAR(heavy.getVelocity().x, 0.666667f, kVelocityTolerance);
  EXPECT_NEAR(fixed.getVelocity().x, 0.0f, kVelocityTolerance);
  EXPECT_NEAR(fixed.getPosition().x, 2.5f, kVelocityTolerance);
}

// Un pas du registre avec n corps « loin » en plus des 2 corps visés.
void CheckClockWithExtraBodies(int _extra_body_count)
{
  cyclone::Explosion explosion = MakeShock();
  SetAge(explosion, 0.2f);
  cyclone::RigidBody bodies[10];
  cyclone::ForceRegistry registry;
  for (int i = 0; i < 2 + _extra_body_count; ++i)
  {
    const real x = i < 2 ? 2.5f : 100.0f;
    SetupBody(bodies[i], {x, 0.0f, 0.0f});
    registry.add(&bodies[i], &explosion);
  }
  registry.updateForces(kDt);
  for (int i = 0; i < 2 + _extra_body_count; ++i)
  {
    bodies[i].integrate(kDt);
  }
  EXPECT_NEAR(bodies[0].getVelocity().x, 1.333333f, kVelocityTolerance);
  EXPECT_NEAR(bodies[1].getVelocity().x, 1.333333f, kVelocityTolerance);
  EXPECT_NEAR(explosion.elapsedTime(), 0.2f, kAgeTolerance);
  explosion.advanceTime(kDt);
  EXPECT_NEAR(explosion.elapsedTime(), 0.216667f, kAgeTolerance);
}

TEST(Explosion, ClockIsIndependentOfBodyCount)
{
  CheckClockWithExtraBodies(0);
  CheckClockWithExtraBodies(8);
}

// Remet les deux corps à leur état de départ puis fait un pas de registre.
void StepRegistry(cyclone::ForceRegistry& _registry,
                  cyclone::RigidBody& _first, cyclone::RigidBody& _second)
{
  SetupBody(_first, {0.5f, 0.0f, 0.0f});
  SetupBody(_second, {0.5f, 0.0f, 0.0f});
  _registry.updateForces(kDt);
  _first.integrate(kDt);
  _second.integrate(kDt);
}

TEST(ForceRegistry, RemoveOnlyMatchingPair)
{
  // Prepare
  cyclone::Explosion generator_a = MakeShock(10.0f, 1.0f, 10.0f);
  cyclone::Explosion generator_b = MakeShock(10.0f, 1.0f, 20.0f);
  cyclone::RigidBody body1;
  cyclone::RigidBody body2;
  cyclone::ForceRegistry registry;
  registry.add(&body1, &generator_a);
  registry.add(&body1, &generator_a);
  registry.add(&body1, &generator_b);
  registry.add(&body2, &generator_a);
  registry.remove(&body1, &generator_a);

  // Run + Check : les deux copies de (body1, A) sont parties
  StepRegistry(registry, body1, body2);
  EXPECT_EQ(registry.size(), 2u);
  EXPECT_NEAR(body1.getVelocity().x * 60.0f, 20.0f, kForceTolerance);
  EXPECT_NEAR(body2.getVelocity().x * 60.0f, 10.0f, kForceTolerance);

  // Run + Check : retirer une 2e fois ne casse rien
  registry.remove(&body1, &generator_a);
  StepRegistry(registry, body1, body2);
  EXPECT_EQ(registry.size(), 2u);
  EXPECT_NEAR(body1.getVelocity().x * 60.0f, 20.0f, kForceTolerance);
  EXPECT_NEAR(body2.getVelocity().x * 60.0f, 10.0f, kForceTolerance);
}

TEST(ForceRegistry, ClearForgetsButDoesNotDestroy)
{
  // Prepare
  cyclone::Explosion explosion = MakeShock();
  cyclone::RigidBody body1;
  cyclone::RigidBody body2;
  cyclone::ForceRegistry registry;
  registry.add(&body1, &explosion);
  registry.add(&body2, &explosion);
  registry.clear();

  // Run + Check : le registre vidé n'applique plus rien
  StepRegistry(registry, body1, body2);
  EXPECT_EQ(registry.size(), 0u);
  EXPECT_NEAR(body1.getVelocity().x, 0.0f, kVelocityTolerance);
  EXPECT_NEAR(body2.getVelocity().x, 0.0f, kVelocityTolerance);

  // Run + Check : l'explosion, elle, existe toujours et fonctionne
  ExpectForce(MeasureForce(explosion, {0.5f, 0.0f, 0.0f}), 100.0f, 0, 0);
}

// Une explosion en cours, un corps détruit en plein souffle.
void RunBlastWithMidDeletion()
{
  cyclone::RigidBody* first = new cyclone::RigidBody();
  cyclone::RigidBody* survivor = new cyclone::RigidBody();
  cyclone::Explosion* explosion = new cyclone::Explosion(MakeShock());
  SetupBody(*first, {0.5f, 0.0f, 0.0f});
  SetupBody(*survivor, {0.6f, 0.0f, 0.0f});
  cyclone::ForceRegistry registry;
  registry.add(first, explosion);
  registry.add(survivor, explosion);
  registry.updateForces(kDt);
  first->integrate(kDt);
  survivor->integrate(kDt);
  registry.removeBody(first);
  delete first;
  for (int tick = 0; tick < 30; ++tick)
  {
    registry.updateForces(kDt);
    survivor->integrate(kDt);
    explosion->advanceTime(kDt);
  }
  EXPECT_TRUE(std::isfinite(survivor->getPosition().x));
  EXPECT_TRUE(std::isfinite(survivor->getVelocity().x));
  EXPECT_EQ(registry.size(), 1u);
  registry.removeGenerator(explosion);
  EXPECT_EQ(registry.size(), 0u);
  delete explosion;
  delete survivor;
}

TEST(Lifetime, UnregisterBeforeMidBlastDeletion)
{
  // Run + Check : deux fois, comme après un reset complet
  RunBlastWithMidDeletion();
  RunBlastWithMidDeletion();
}

// EX15 · SiegeLab.ExplosiveImpactCanCauseIndirectCageDamage : à écrire
// après la fusion avec la branche S1 (lanceur, projectiles, cage,
// PhysicsWorld et événements de collision nécessaires).

}  // namespace
}  // namespace siege_lab
