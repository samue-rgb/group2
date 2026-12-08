#pragma once

#include "route_types.hpp"

#include <string>
#include <vector>

enum class ScenarioType {
    UniformCity,
    ClusteredZones
};

std::vector<Stop> generate_scenario(ScenarioType type, int num_stops, unsigned int seed = 42);
std::string scenario_name(ScenarioType type);
