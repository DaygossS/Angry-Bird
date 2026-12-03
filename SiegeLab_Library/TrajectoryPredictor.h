#pragma once
#include <vector>
#include "ShotSettings.h"

class TrajectoryPredictor {

public:

	std::vector<cyclone::Vector3> Predict(const ShotSettings& settings) const;
};