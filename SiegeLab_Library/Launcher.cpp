#include "pch.h"
#include "Launcher.h"
#include "WorldConvention.h"
#include "raymath.h"

void Launcher::setAim(float newYaw, float newPitch) {
	yaw = Clamp(newYaw, -30.0f, 30.0f);
	pitch = Clamp(newPitch, 5.0f, 55.0f);
}

void Launcher::setSpeed(float newSpeed) {
	speed = Clamp(newSpeed, 8.0f, 22.0f);
}

void Launcher::setProjectileKind(ProjectileKind newKind) {
	projectileKind = newKind;
}

ShotSettings Launcher::shotSettings() const {

	const float yawRadians = yaw * R_PI / 180;
	const float pitchRadians = pitch * R_PI / 180;

	ShotSettings settings;

	settings.origin = SiegeLab::GetLauncherPosition();
	settings.direction = cyclone::Vector3(real_cos(pitchRadians) * real_cos(yawRadians),
		real_sin(pitchRadians),
		real_cos(pitchRadians) * real_sin(yawRadians));

	settings.speed = speed;
	settings.projectileKind = projectileKind;
	
	return settings;
}