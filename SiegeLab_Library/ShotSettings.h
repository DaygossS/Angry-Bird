#pragma once
#include <cyclone/cyclone.h>

enum class ProjectileKind {
	Standard,
	Heavy
};

class ShotSettings {

public:

	cyclone::Vector3 origin;
	cyclone::Vector3 direction;
	cyclone::real speed = 0;
	ProjectileKind projectileKind = ProjectileKind::Standard;
};