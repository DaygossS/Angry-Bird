/*
 * Implementation file for the rigid body force generators.
 *
 * Part of the Cyclone physics system.
 *
 * Copyright (c) Icosagon 2003. All Rights Reserved.
 *
 * This software is distributed under license. Use of this software
 * implies agreement with all terms and conditions of the accompanying
 * software license.
 */

#include "../include/cyclone/fgen.h"

#include <algorithm>

using namespace cyclone;

namespace
{
    // Below this distance there is no radial direction: no radial force.
    const real kDistanceEpsilon = (real)1e-8;
    // Inclusive radii compared with a small margin for float rounding.
    const real kRadiusTolerance = (real)1e-5;
    // Reference taper multiplier k of the shock profile.
    const real kShockTaper = 1;
    // Gameplay cap of the velocity factor of the shock.
    const real kMaxShockVelocityFactor = 3;
}

void ForceRegistry::updateForces(real duration)
{
    Registry::iterator i = registrations.begin();
    for (; i != registrations.end(); i++)
    {
        i->fg->updateForce(i->body, duration);
    }
}

void ForceRegistry::add(RigidBody *body, ForceGenerator *fg)
{
    ForceRegistry::ForceRegistration registration;
    registration.body = body;
    registration.fg = fg;
    registrations.push_back(registration);
}

void ForceRegistry::remove(RigidBody *body, ForceGenerator *fg)
{
    // Removes every copy of the pair, and only that pair.
    registrations.erase(
        std::remove_if(registrations.begin(), registrations.end(),
            [body, fg](const ForceRegistration &registration) {
                return registration.body == body && registration.fg == fg;
            }),
        registrations.end());
}

void ForceRegistry::removeBody(RigidBody *body)
{
    registrations.erase(
        std::remove_if(registrations.begin(), registrations.end(),
            [body](const ForceRegistration &registration) {
                return registration.body == body;
            }),
        registrations.end());
}

void ForceRegistry::removeGenerator(ForceGenerator *fg)
{
    registrations.erase(
        std::remove_if(registrations.begin(), registrations.end(),
            [fg](const ForceRegistration &registration) {
                return registration.fg == fg;
            }),
        registrations.end());
}

void ForceRegistry::clear()
{
    // Forgets the links only: bodies and generators are not deleted.
    registrations.clear();
}

unsigned ForceRegistry::size() const
{
    return (unsigned)registrations.size();
}

Buoyancy::Buoyancy(const Vector3 &cOfB, real maxDepth, real volume,
                   real waterHeight, real liquidDensity /* = 1000.0f */)
{
    centreOfBuoyancy = cOfB;
    Buoyancy::liquidDensity = liquidDensity;
    Buoyancy::maxDepth = maxDepth;
    Buoyancy::volume = volume;
    Buoyancy::waterHeight = waterHeight;
}

void Buoyancy::updateForce(RigidBody *body, real duration)
{
    // Calculate the submersion depth
    Vector3 pointInWorld = body->getPointInWorldSpace(centreOfBuoyancy);
    real depth = pointInWorld.y;

    // Check if we're out of the water
    if (depth >= waterHeight + maxDepth) return;
    Vector3 force(0,0,0);

    // Check if we're at maximum depth
    if (depth <= waterHeight - maxDepth)
    {
        force.y = liquidDensity * volume;
        body->addForceAtBodyPoint(force, centreOfBuoyancy);
        return;
    }

    // Otherwise we are partly submerged
    force.y = liquidDensity * volume *
        (depth - maxDepth - waterHeight) / 2 * maxDepth;
    body->addForceAtBodyPoint(force, centreOfBuoyancy);
}

Gravity::Gravity(const Vector3& gravity)
: gravity(gravity)
{
}

void Gravity::updateForce(RigidBody* body, real duration)
{
    // Check that we do not have infinite mass
    if (!body->hasFiniteMass()) return;

    // Apply the mass-scaled force to the body
    body->addForce(gravity * body->getMass());
}

Spring::Spring(const Vector3 &localConnectionPt,
               RigidBody *other,
               const Vector3 &otherConnectionPt,
               real springConstant,
               real restLength)
: connectionPoint(localConnectionPt),
  otherConnectionPoint(otherConnectionPt),
  other(other),
  springConstant(springConstant),
  restLength(restLength)
{
}

void Spring::updateForce(RigidBody* body, real duration)
{
    // Calculate the two ends in world space
    Vector3 lws = body->getPointInWorldSpace(connectionPoint);
    Vector3 ows = other->getPointInWorldSpace(otherConnectionPoint);

    // Calculate the vector of the spring
    Vector3 force = lws - ows;

    // Calculate the magnitude of the force
    real magnitude = force.magnitude();
    magnitude = real_abs(magnitude - restLength);
    magnitude *= springConstant;

    // Calculate the final force and apply it
    force.normalise();
    force *= -magnitude;
    body->addForceAtPoint(force, lws);
}

Aero::Aero(const Matrix3 &tensor, const Vector3 &position, const Vector3 *windspeed)
{
    Aero::tensor = tensor;
    Aero::position = position;
    Aero::windspeed = windspeed;
}

void Aero::updateForce(RigidBody *body, real duration)
{
    Aero::updateForceFromTensor(body, duration, tensor);
}

void Aero::updateForceFromTensor(RigidBody *body, real duration,
                                 const Matrix3 &tensor)
{
    // Calculate total velocity (windspeed and body's velocity).
    Vector3 velocity = body->getVelocity();
    velocity += *windspeed;

    // Calculate the velocity in body coordinates
    Vector3 bodyVel = body->getTransform().transformInverseDirection(velocity);

    // Calculate the force in body coordinates
    Vector3 bodyForce = tensor.transform(bodyVel);
    Vector3 force = body->getTransform().transformDirection(bodyForce);

    // Apply the force
    body->addForceAtBodyPoint(force, position);
}

AeroControl::AeroControl(const Matrix3 &base, const Matrix3 &min, const Matrix3 &max,
                              const Vector3 &position, const Vector3 *windspeed)
:
Aero(base, position, windspeed)
{
    AeroControl::minTensor = min;
    AeroControl::maxTensor = max;
    controlSetting = 0.0f;
}

Matrix3 AeroControl::getTensor()
{
    if (controlSetting <= -1.0f) return minTensor;
    else if (controlSetting >= 1.0f) return maxTensor;
    else if (controlSetting < 0)
    {
        return Matrix3::linearInterpolate(minTensor, tensor, controlSetting+1.0f);
    }
    else if (controlSetting > 0)
    {
        return Matrix3::linearInterpolate(tensor, maxTensor, controlSetting);
    }
    else return tensor;
}

void AeroControl::setControl(real value)
{
    controlSetting = value;
}

void AeroControl::updateForce(RigidBody *body, real duration)
{
    Matrix3 tensor = getTensor();
    Aero::updateForceFromTensor(body, duration, tensor);
}

Explosion::Explosion()
    : timePassed(0),
      detonation(0, 0, 0),
      implosionMaxRadius(3),
      implosionMinRadius((real)0.15),
      implosionDuration((real)0.12),
      implosionForce(12),
      shockwaveSpeed(20),
      shockwaveThickness((real)0.5),
      peakConcussionForce(80),
      concussionDuration((real)0.8),
      peakConvectionForce(8),
      chimneyRadius(2),
      chimneyHeight(4),
      convectionDuration(2)
{
}

void Explosion::updateForce(RigidBody* body, real duration)
{
    // Fixed bodies (infinite mass) never move.
    if (body == nullptr || body->getInverseMass() <= 0 || !(duration > 0))
    {
        return;
    }
    const Vector3 position = body->getPosition();
    // The three phases can overlap: Cyclone sums the forces.
    body->addForce(implosionForceAt(position));
    body->addForce(shockForceAt(position, body->getVelocity()));
    body->addForce(convectionForceAt(position));
}

void Explosion::updateForce(Particle *particle, real duration)
{
}

void Explosion::advanceTime(real duration)
{
    if (duration > 0)
    {
        timePassed += duration;
    }
}

void Explosion::resetTime()
{
    timePassed = 0;
}

real Explosion::elapsedTime() const
{
    return timePassed;
}

real Explosion::totalDuration() const
{
    const real shock = isShockEnabled() ? concussionDuration : 0;
    const real convection = isConvectionEnabled() ? convectionDuration : 0;
    return implosionPhaseDuration() + (shock > convection ? shock : convection);
}

bool Explosion::hasExpired() const
{
    return timePassed >= totalDuration();
}

// An invalid setting (negative value, empty radius...) disables its phase.
bool Explosion::isImplosionEnabled() const
{
    return implosionDuration > 0 && implosionForce > 0
        && implosionMinRadius >= 0 && implosionMinRadius <= implosionMaxRadius;
}

bool Explosion::isShockEnabled() const
{
    return concussionDuration > 0 && peakConcussionForce > 0
        && shockwaveSpeed > 0 && shockwaveThickness > 0;
}

bool Explosion::isConvectionEnabled() const
{
    return convectionDuration > 0 && peakConvectionForce > 0
        && chimneyRadius > 0 && chimneyHeight > 0;
}

real Explosion::implosionPhaseDuration() const
{
    return isImplosionEnabled() ? implosionDuration : 0;
}

Vector3 Explosion::implosionForceAt(const Vector3 &position) const
{
    if (!isImplosionEnabled() || timePassed < 0
        || timePassed >= implosionDuration)
    {
        return Vector3();
    }
    const Vector3 offset = position - detonation;
    const real distance = offset.magnitude();
    if (distance <= kDistanceEpsilon
        || distance < implosionMinRadius - kRadiusTolerance
        || distance > implosionMaxRadius + kRadiusTolerance)
    {
        return Vector3();
    }
    // Minus sign: the force points toward the detonation.
    return offset * (-implosionForce / distance);
}

Vector3 Explosion::shockForceAt(const Vector3 &position,
                                const Vector3 &velocity) const
{
    const real shockAge = timePassed - implosionPhaseDuration();
    if (!isShockEnabled() || shockAge < 0 || shockAge >= concussionDuration)
    {
        return Vector3();
    }
    const Vector3 offset = position - detonation;
    const real distance = offset.magnitude();
    const real profile = shockProfile(distance, shockAge);
    if (distance <= kDistanceEpsilon || profile <= 0)
    {
        return Vector3();
    }
    const Vector3 direction = offset * (1 / distance);
    const real timeFactor = 1 - shockAge / concussionDuration;
    // A body already flying away gets less force, one coming back gets more.
    const real radialSpeed = velocity.scalarProduct(direction);
    real velocityFactor = 1 - radialSpeed / shockwaveSpeed;
    velocityFactor = std::clamp(velocityFactor, (real)0,
                                kMaxShockVelocityFactor);
    return direction * (peakConcussionForce * profile * timeFactor
                        * velocityFactor);
}

real Explosion::shockProfile(real distance, real shockAge) const
{
    const real front = shockwaveSpeed * shockAge;
    const real taper = kShockTaper * shockwaveThickness;
    const real back = front + shockwaveThickness;
    if (distance < front - taper || distance > back + taper)
    {
        return 0;
    }
    if (distance < front)
    {
        return 1 - (front - distance) / taper;
    }
    if (distance <= back)
    {
        return 1;
    }
    return 1 - (distance - back) / taper;
}

Vector3 Explosion::convectionForceAt(const Vector3 &position) const
{
    const real age = timePassed - implosionPhaseDuration();
    if (!isConvectionEnabled() || age < 0 || age >= convectionDuration)
    {
        return Vector3();
    }
    const real dx = position.x - detonation.x;
    const real dz = position.z - detonation.z;
    const real horizontal = real_sqrt(dx * dx + dz * dz);
    const real height = position.y - detonation.y;
    if (horizontal >= chimneyRadius || height < 0 || height >= chimneyHeight)
    {
        return Vector3();
    }
    const real radialFactor = 1 - horizontal / chimneyRadius;
    const real timeFactor = 1 - age / convectionDuration;
    return Vector3(0, peakConvectionForce * radialFactor * timeFactor, 0);
}