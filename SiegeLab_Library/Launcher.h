#pragma once
#include "ShotSettings.h"
#include "raylib.h"

class Launcher {

public:

	void setAim(float yawDegrees, float pitchDegrees);
	void setSpeed(float newSpeed);
	void setProjectileKind(ProjectileKind newKind);
	
	ShotSettings shotSettings() const;

private:

	float yaw = 0.0f;
	float pitch = 45.0f;
	float speed = 20.0f; // m/s

	ProjectileKind projectileKind = ProjectileKind::Standard;
};