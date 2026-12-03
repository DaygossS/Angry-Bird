#pragma once
#include "ShotSettings.h"
#include "input_snapshot.h"
#include "raylib.h"

class Launcher {

public:

	void setAim(float yawDegrees, float pitchDegrees);
	void setSpeed(float newSpeed);
	void setProjectileKind(ProjectileKind newKind);
	void aim(const siege_lab::InputSnapshot& input, float dt);

	ShotSettings shotSettings() const;

private:

	float yaw = 0.0f;
	float pitch = 45.0f;
	float speed = 20.0f;

	float yawRate = 20.0f;
	float pitchRate = 17.0f;
	float speedRate = 5.0f;

	ProjectileKind projectileKind = ProjectileKind::Standard;
};