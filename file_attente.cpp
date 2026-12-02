//static void ExpectSameDirection(const ShotSettings& a, const ShotSettings& b) {
//
//	EXPECT_NEAR(a.direction.x, b.direction.x, 1e-3f);
//	EXPECT_NEAR(a.direction.y, b.direction.y, 1e-3f);
//	EXPECT_NEAR(a.direction.z, b.direction.z, 1e-3f);
//}
//
//TEST(Launcher, HoldDForOneSecondTurnsTwentyDegrees) {
//
//	Launcher launcher;
//	siege_lab::InputSnapshot input;
//	input.keys[(int)siege_lab::E_Keys::D] = true;
//
//	launcher.aim(input, 1.0f);
//
//	Launcher expected;
//	expected.setAim(20.0f, 45.0f);
//
//	ExpectSameDirection(launcher.shotSettings(), expected.shotSettings());
//}
//
//TEST(Launcher, HoldDOrAForLongStopsAtYawLimits) {
//
//	Launcher launcher;
//	siege_lab::InputSnapshot input;
//
//	input.keys[(int)siege_lab::E_Keys::D] = true;
//	for (int i = 0; i < 10; i++) {
//		launcher.aim(input, 1.0f);
//	}
//
//	Launcher right;
//	right.setAim(30.0f, 45.0f);
//	ExpectSameDirection(launcher.shotSettings(), right.shotSettings());
//
//	input.keys[(int)siege_lab::E_Keys::D] = false;
//	input.keys[(int)siege_lab::E_Keys::A] = true;
//	for (int i = 0; i < 10; i++) {
//		launcher.aim(input, 1.0f);
//	}
//
//	Launcher left;
//	left.setAim(-30.0f, 45.0f);
//	ExpectSameDirection(launcher.shotSettings(), left.shotSettings());
//}
//
//TEST(Launcher, AAndDTogetherDoNotMove) {
//
//	Launcher launcher;
//	siege_lab::InputSnapshot input;
//	input.keys[(int)siege_lab::E_Keys::A] = true;
//	input.keys[(int)siege_lab::E_Keys::D] = true;
//
//	launcher.aim(input, 1.0f);
//
//	Launcher untouched;
//	ExpectSameDirection(launcher.shotSettings(), untouched.shotSettings());
//}
//
//TEST(Launcher, NoKeyDoesNotChangeAnything) {
//
//	Launcher launcher;
//	siege_lab::InputSnapshot input;
//
//	launcher.aim(input, 1.0f);
//
//	Launcher untouched;
//	ExpectSameDirection(launcher.shotSettings(), untouched.shotSettings());
//	EXPECT_NEAR(launcher.shotSettings().speed, untouched.shotSettings().speed, 1e-3f);
//	EXPECT_EQ(launcher.shotSettings().projectileKind, untouched.shotSettings().projectileKind);
//}
//
//TEST(Launcher, WAndSChangePitchAndStopAtLimits) {
//
//	Launcher launcher;
//	siege_lab::InputSnapshot input;
//
//	input.keys[(int)siege_lab::E_Keys::W] = true;
//	launcher.aim(input, 0.5f);
//
//	Launcher half;
//	half.setAim(0.0f, 53.5f);
//	ExpectSameDirection(launcher.shotSettings(), half.shotSettings());
//
//	for (int i = 0; i < 10; i++) {
//		launcher.aim(input, 1.0f);
//	}
//
//	Launcher top;
//	top.setAim(0.0f, 55.0f);
//	ExpectSameDirection(launcher.shotSettings(), top.shotSettings());
//
//	input.keys[(int)siege_lab::E_Keys::W] = false;
//	input.keys[(int)siege_lab::E_Keys::S] = true;
//	for (int i = 0; i < 10; i++) {
//		launcher.aim(input, 1.0f);
//	}
//
//	Launcher bottom;
//	bottom.setAim(0.0f, 5.0f);
//	ExpectSameDirection(launcher.shotSettings(), bottom.shotSettings());
//}
//
//TEST(Launcher, QAndEChangeSpeedAndStopAtLimits) {
//
//	Launcher launcher;
//	siege_lab::InputSnapshot input;
//
//	input.keys[(int)siege_lab::E_Keys::Q] = true;
//	launcher.aim(input, 1.0f);
//	EXPECT_NEAR(launcher.shotSettings().speed, 15.0f, 1e-3f);
//
//	for (int i = 0; i < 10; i++) {
//		launcher.aim(input, 1.0f);
//	}
//	EXPECT_NEAR(launcher.shotSettings().speed, 8.0f, 1e-3f);
//
//	input.keys[(int)siege_lab::E_Keys::Q] = false;
//	input.keys[(int)siege_lab::E_Keys::E] = true;
//	for (int i = 0; i < 10; i++) {
//		launcher.aim(input, 1.0f);
//	}
//	EXPECT_NEAR(launcher.shotSettings().speed, 22.0f, 1e-3f);
//}
//
//TEST(Launcher, NumberKeysSelectProjectileKind) {
//
//	Launcher launcher;
//	siege_lab::InputSnapshot input;
//
//	input.keys[(int)siege_lab::E_Keys::Two] = true;
//	launcher.aim(input, 0.016f);
//	EXPECT_EQ(launcher.shotSettings().projectileKind, ProjectileKind::Heavy);
//
//	input.keys[(int)siege_lab::E_Keys::Two] = false;
//	input.keys[(int)siege_lab::E_Keys::One] = true;
//	launcher.aim(input, 0.016f);
//	EXPECT_EQ(launcher.shotSettings().projectileKind, ProjectileKind::Standard);
//}