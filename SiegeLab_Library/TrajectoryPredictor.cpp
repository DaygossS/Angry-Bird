#include "pch.h"
#include "TrajectoryPredictor.h"
#include "WorldConvention.h"

std::vector<cyclone::Vector3> TrajectoryPredictor::predictUntilContact(const ShotSettings& settings) const {

	cyclone::Particle particle;
	particle.setMass(1);
	particle.setDamping(1);
	particle.setPosition(settings.origin);
	particle.setVelocity(settings.direction * settings.speed);
	particle.setAcceleration(SiegeLab::GetGravity());

	std::vector<cyclone::Vector3> points;
	points.push_back(particle.getPosition());

	while (particle.getPosition().y > 0) {

		particle.integrate(SiegeLab::kFixedDeltaTime);

		cyclone::Vector3 position = particle.getPosition();
		if (position.y < 0) {
			position.y = 0;
		}
		points.push_back(position);
	}

	return points;
}