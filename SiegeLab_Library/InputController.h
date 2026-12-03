#pragma once
#include "raylib.h"
#include "input_snapshot.h"
#include "Launcher.h"

class InputController {

public:

	void Selecting(const Camera3D& camera, Vector3 spherePosition, float sphereRadius);
	bool IsSelected() const;
	Ray GetRay() const;

	void UpdateGestures();
	void DrawGestureMessage() const;

	void Aim(const siege_lab::InputSnapshot& input, float dt);

	siege_lab::InputSnapshot capture() const;

private:
	int raylibKeys[(int)siege_lab::E_Keys::Count] = {
		KEY_A,
		KEY_D,
		KEY_W,
		KEY_S,
		KEY_Q,
		KEY_E,
		KEY_ONE,
		KEY_TWO,
		KEY_THREE,
		KEY_SPACE
	};

	Ray ray = { 0 };
	RayCollision collision = { 0 };

	int lastGesture = GESTURE_NONE;
	float messageTimer = 0.0f;

	double pressTime = 0.0;
	bool wasDragged = false;

	float yawRate = 20.0f;
	float pitchRate = 17.0f;
	float speedRate = 5.0f;
};