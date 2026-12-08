#include "scenario_gen.hpp"

#include <algorithm>
#include <random>
#include <string>
#include <vector>

std::string scenario_name(ScenarioType type) {
    switch (type) {
        case ScenarioType::UniformCity:
            return "UniformCity";
        case ScenarioType::ClusteredZones:
            return "ClusteredZones";
        default:
            return "Unknown";
    }
}

std::vector<Stop> generate_scenario(ScenarioType type, int num_stops, unsigned int seed) {
    std::vector<Stop> stops;
    if (num_stops <= 0) {
        return stops;
    }

    stops.reserve(static_cast<std::size_t>(num_stops));
    std::mt19937 rng(seed);
    std::uniform_real_distribution<double> coord_dist(0.0, 100.0);
    std::uniform_real_distribution<double> demand_dist(1.0, 10.0);

    // Index 0 is the central depot
    Stop depot;
    depot.id = 0;
    depot.x = 50.0;
    depot.y = 50.0;
    depot.demand = 0.0;
    stops.push_back(depot);

    if (type == ScenarioType::UniformCity) {
        for (int i = 1; i < num_stops; ++i) {
            Stop s;
            s.id = i;
            s.x = coord_dist(rng);
            s.y = coord_dist(rng);
            s.demand = std::round(demand_dist(rng) * 10.0) / 10.0;
            stops.push_back(s);
        }
    } else {
        // ClusteredZones: 4 neighborhood hubs around the city
        const std::vector<std::pair<double, double>> centers = {
            {20.0, 20.0},
            {80.0, 22.0},
            {22.0, 78.0},
            {78.0, 80.0}
        };
        std::normal_distribution<double> spread_dist(0.0, 7.5);
        std::uniform_int_distribution<std::size_t> cluster_pick(0, centers.size() - 1);

        for (int i = 1; i < num_stops; ++i) {
            const auto& center = centers[cluster_pick(rng)];
            Stop s;
            s.id = i;
            s.x = std::clamp(center.first + spread_dist(rng), 0.0, 100.0);
            s.y = std::clamp(center.second + spread_dist(rng), 0.0, 100.0);
            s.demand = std::round(demand_dist(rng) * 10.0) / 10.0;
            stops.push_back(s);
        }
    }

    
    return stops;
}
