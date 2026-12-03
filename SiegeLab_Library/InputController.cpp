#include "pch.h"
#include "InputController.h"

void InputController::Selecting(const Camera3D& camera, Vector3 spherePosition, float sphereRadius) {

	if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {

		if (!collision.hit) {
			ray = GetScreenToWorldRay(GetMousePosition(), camera);
			collision = GetRayCollisionSphere(ray, spherePosition, sphereRadius);
		}
		else {
			collision.hit = false;
		}
	}
}

bool InputController::IsSelected() const {
	return collision.hit;
}

Ray InputController::GetRay() const {
	return ray;
}

void InputController::UpdateGestures() {

	const float tapMaxTime = 0.3f;
	const int currentGesture = GetGestureDetected();

	if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
		pressTime = GetTime();
		wasDragged = false;
	}

	if (currentGesture == GESTURE_DRAG) {
		wasDragged = true;
		lastGesture = GESTURE_DRAG;
		messageTimer = 0.5f;
	}

	else if (currentGesture == GESTURE_HOLD && GetTime() - pressTime >= tapMaxTime) {
		lastGesture = GESTURE_HOLD;
		messageTimer = 0.5f;
	}

	else if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT) && !wasDragged && GetTime() - pressTime < tapMaxTime) {
		lastGesture = GESTURE_TAP;
		messageTimer = 0.5f;
	}

	else if (messageTimer > 0.0f) {
		messageTimer -= GetFrameTime();
	}
}

void InputController::DrawGestureMessage() const {

	if (messageTimer <= 0.0f) {
		return;
	}

	const char* text = "";
	Color color = BLACK;

	if (lastGesture == GESTURE_TAP) {
		text = "TAP";
		color = BLUE;
	}
	else if (lastGesture == GESTURE_HOLD) {
		text = "HOLD";
		color = BLACK;
	}
	else if (lastGesture == GESTURE_DRAG) {
		text = "DRAG";
		color = GREEN;
	}

	DrawText(text, (GetScreenWidth() - MeasureText(text, 30)) / 2, 100, 30, color);
}

siege_lab::InputSnapshot InputController::capture() const {

	siege_lab::InputSnapshot snapshot;

	for (int i = 0; i < (int)siege_lab::E_Keys::Count; ++i)
	{
		snapshot.keys[i] = IsKeyDown(raylibKeys[i]);
	}
	return snapshot;
}