#pragma once
#include <vector>
#include "ShotSettings.h"

class TrajectoryPredictor {

public:

	// Renvoie les points du tir, de l'origine jusqu'au contact avec le sol (y = 0).
	std::vector<cyclone::Vector3> predictUntilContact(const ShotSettings& settings) const;
};