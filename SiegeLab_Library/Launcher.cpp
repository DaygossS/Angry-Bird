#include "pch.h"
#include "Launcher.h"
#include "WorldConvention.h"

void Launcher::setAim(float newYaw, float newPitch) {
	yaw = newYaw;
	pitch = newPitch;
}

void Launcher::setSpeed(float newSpeed) {
	speed = newSpeed;
}

ShotSettings Launcher::shotSettings() const {

	ShotSettings settings;
	settings.origin = SiegeLab::GetLauncherPosition();
	settings.direction = cyclone::Vector3(real_cos(pitch) * real_cos(yaw),
	                                      real_sin(pitch),
	                                      real_cos(pitch) * real_sin(yaw));
	settings.speed = speed;
	return settings;
}