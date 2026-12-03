#pragma once

#include <cyclone/core.h>

namespace SiegeLab
{
    inline constexpr cyclone::real kFixedDeltaTime = static_cast<cyclone::real>(1.0 / 60.0);

    cyclone::Vector3 GetGravity();
    cyclone::Vector3 GetLauncherPosition();
}
