#include <gtest/gtest.h>

#include "Launcher.h"
#include "WorldConvention.h"

TEST(Launcher, DefaultAim) {

	Launcher launcher;
	launcher.setAim(0.0f, 45.0f);

	const ShotSettings settings = launcher.shotSettings();

	EXPECT_NEAR(settings.direction.x, 0.7071f, 1e-3f);
	EXPECT_NEAR(settings.direction.y, 0.7071f, 1e-3f);
	EXPECT_NEAR(settings.direction.z, 0.0f, 1e-3f);
}

TEST(Launcher, PositiveYaw) {
	Launcher launcher;

	launcher.setAim(20.0f, 30.0f);
	const ShotSettings right = launcher.shotSettings();

	launcher.setAim(-20.0f, 30.0f);
	const ShotSettings left = launcher.shotSettings();

	EXPECT_GT(right.direction.z, 0.0f);
	EXPECT_LT(left.direction.z, 0.0f);
	EXPECT_GT(right.direction.x, 0.0f);
	EXPECT_GT(left.direction.x, 0.0f);
}

TEST(Launcher, DirectionNormalized) {

	Launcher launcher;

	launcher.setAim(0.0f, 5.0f);
	EXPECT_NEAR(launcher.shotSettings().direction.magnitude(), 1.0f, 1e-3f);

	launcher.setAim(30.0f, 55.0f);
	EXPECT_NEAR(launcher.shotSettings().direction.magnitude(), 1.0f, 1e-3f);

	launcher.setAim(-17.0f, 33.0f);
	EXPECT_NEAR(launcher.shotSettings().direction.magnitude(), 1.0f, 1e-3f);
}

TEST(Launcher, AimSpeedClamped){

	Launcher launcher;

	launcher.setAim(100.0f, 100.0f);
	const ShotSettings high = launcher.shotSettings();
	launcher.setAim(30.0f, 55.0f);
	const ShotSettings highLimit = launcher.shotSettings();

	EXPECT_NEAR(high.direction.x, highLimit.direction.x, 1e-3f);
	EXPECT_NEAR(high.direction.y, highLimit.direction.y, 1e-3f);
	EXPECT_NEAR(high.direction.z, highLimit.direction.z, 1e-3f);

	launcher.setAim(-100.0f, -100.0f);
	const ShotSettings low = launcher.shotSettings();
	launcher.setAim(-30.0f, 5.0f);
	const ShotSettings lowLimit = launcher.shotSettings();

	EXPECT_NEAR(low.direction.x, lowLimit.direction.x, 1e-3f);
	EXPECT_NEAR(low.direction.y, lowLimit.direction.y, 1e-3f);
	EXPECT_NEAR(low.direction.z, lowLimit.direction.z, 1e-3f);

	launcher.setSpeed(100.0f);
	EXPECT_NEAR(launcher.shotSettings().speed, 22.0f, 1e-3f);

	launcher.setSpeed(1.0f);
	EXPECT_NEAR(launcher.shotSettings().speed, 8.0f, 1e-3f);
}

TEST(Launcher, ShotSettingsAreDeterministicAndComplete) {

	Launcher launcher;
	launcher.setAim(10.0f, 40.0f);
	launcher.setSpeed(15.0f);
	launcher.setProjectileKind(ProjectileKind::Heavy);

	const ShotSettings first = launcher.shotSettings();
	const ShotSettings second = launcher.shotSettings();
	const cyclone::Vector3 origin = SiegeLab::GetLauncherPosition();

	EXPECT_NEAR(first.direction.x, second.direction.x, 1e-6f);
	EXPECT_NEAR(first.direction.y, second.direction.y, 1e-6f);
	EXPECT_NEAR(first.direction.z, second.direction.z, 1e-6f);
	EXPECT_NEAR(first.speed, 15.0f, 1e-3f);
	EXPECT_EQ(first.projectileKind, ProjectileKind::Heavy);
	EXPECT_NEAR(first.origin.x, origin.x, 1e-3f);
	EXPECT_NEAR(first.origin.y, origin.y, 1e-3f);
	EXPECT_NEAR(first.origin.z, origin.z, 1e-3f);
}

static void ExpectSameDirection(const ShotSettings& a, const ShotSettings& b) {

	EXPECT_NEAR(a.direction.x, b.direction.x, 1e-3f);
	EXPECT_NEAR(a.direction.y, b.direction.y, 1e-3f);
	EXPECT_NEAR(a.direction.z, b.direction.z, 1e-3f);
}

TEST(Launcher, TurnsTwentyDegrees) {

	Launcher launcher;
	siege_lab::InputSnapshot input;
	input.keys[(int)siege_lab::E_Keys::D] = true;

	launcher.aim(input, 1.0f);

	Launcher expected;
	expected.setAim(20.0f, 45.0f);

	ExpectSameDirection(launcher.shotSettings(), expected.shotSettings());
}

TEST(Launcher, LongStopsYawLimits) {

	Launcher launcher;
	siege_lab::InputSnapshot input;

	input.keys[(int)siege_lab::E_Keys::D] = true;
	for (int i = 0; i < 10; i++) {
		launcher.aim(input, 1.0f);
	}

	Launcher right;
	right.setAim(30.0f, 45.0f);
	ExpectSameDirection(launcher.shotSettings(), right.shotSettings());

	input.keys[(int)siege_lab::E_Keys::D] = false;
	input.keys[(int)siege_lab::E_Keys::A] = true;
	for (int i = 0; i < 10; i++) {
		launcher.aim(input, 1.0f);
	}

	Launcher left;
	left.setAim(-30.0f, 45.0f);
	ExpectSameDirection(launcher.shotSettings(), left.shotSettings());
}

TEST(Launcher, DoNotMove) {

	Launcher launcher;
	siege_lab::InputSnapshot input;
	input.keys[(int)siege_lab::E_Keys::A] = true;
	input.keys[(int)siege_lab::E_Keys::D] = true;

	launcher.aim(input, 1.0f);

	Launcher untouched;
	ExpectSameDirection(launcher.shotSettings(), untouched.shotSettings());
}

TEST(Launcher, NoKeyDoesNotChangeAnything) {

	Launcher launcher;
	siege_lab::InputSnapshot input;

	launcher.aim(input, 1.0f);

	Launcher untouched;
	ExpectSameDirection(launcher.shotSettings(), untouched.shotSettings());
	EXPECT_NEAR(launcher.shotSettings().speed, untouched.shotSettings().speed, 1e-3f);
	EXPECT_EQ(launcher.shotSettings().projectileKind, untouched.shotSettings().projectileKind);
}

TEST(Launcher, ChangePitchAndStopAtLimits) {

	Launcher launcher;
	siege_lab::InputSnapshot input;

	input.keys[(int)siege_lab::E_Keys::W] = true;
	launcher.aim(input, 0.5f);

	Launcher half;
	half.setAim(0.0f, 53.5f);
	ExpectSameDirection(launcher.shotSettings(), half.shotSettings());

	for (int i = 0; i < 10; i++) {
		launcher.aim(input, 1.0f);
	}

	Launcher top;
	top.setAim(0.0f, 55.0f);
	ExpectSameDirection(launcher.shotSettings(), top.shotSettings());

	input.keys[(int)siege_lab::E_Keys::W] = false;
	input.keys[(int)siege_lab::E_Keys::S] = true;
	for (int i = 0; i < 10; i++) {
		launcher.aim(input, 1.0f);
	}

	Launcher bottom;
	bottom.setAim(0.0f, 5.0f);
	ExpectSameDirection(launcher.shotSettings(), bottom.shotSettings());
}

TEST(Launcher, ChangeSpeedStopLimits) {

	Launcher launcher;
	siege_lab::InputSnapshot input;

	input.keys[(int)siege_lab::E_Keys::Q] = true;
	launcher.aim(input, 1.0f);
	EXPECT_NEAR(launcher.shotSettings().speed, 15.0f, 1e-3f);

	for (int i = 0; i < 10; i++) {
		launcher.aim(input, 1.0f);
	}
	EXPECT_NEAR(launcher.shotSettings().speed, 8.0f, 1e-3f);

	input.keys[(int)siege_lab::E_Keys::Q] = false;
	input.keys[(int)siege_lab::E_Keys::E] = true;
	for (int i = 0; i < 10; i++) {
		launcher.aim(input, 1.0f);
	}
	EXPECT_NEAR(launcher.shotSettings().speed, 22.0f, 1e-3f);
}

TEST(Launcher, NumberKeysSelectProjectileKind) {

	Launcher launcher;
	siege_lab::InputSnapshot input;

	input.keys[(int)siege_lab::E_Keys::Two] = true;
	launcher.aim(input, 0.016f);
	EXPECT_EQ(launcher.shotSettings().projectileKind, ProjectileKind::Heavy);

	input.keys[(int)siege_lab::E_Keys::Two] = false;
	input.keys[(int)siege_lab::E_Keys::One] = true;
	launcher.aim(input, 0.016f);
	EXPECT_EQ(launcher.shotSettings().projectileKind, ProjectileKind::Standard);
}