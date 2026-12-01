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