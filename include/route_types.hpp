#pragma once

#include <cmath>
#include <string>
#include <vector>

struct Stop {
    int id = 0;
    double x = 0.0;
    double y = 0.0;
    double demand = 0.0;
};

struct RouteResult {
    std::string algorithm_name;
    std::vector<int> tour; // Indices into stops vector (starting at depot index 0)
    double total_distance = 0.0;
    double elapsed_ms = 0.0;
};

struct VehicleRoute {
    int vehicle_id = 0;
    std::vector<int> stops; // Stop indices served by this vehicle
    double total_distance = 0.0;
    double total_load = 0.0;
};

inline double euclidean_distance(const Stop& a, const Stop& b) {
    const double dx = a.x - b.x;
    const double dy = a.y - b.y;
    return std::sqrt(dx * dx + dy * dy);
}


inline double compute_tour_distance(const std::vector<Stop>& stops, const std::vector<int>& tour) {
    if (tour.size() < 2 || stops.empty()) {
        return 0.0;
    }
    double total = 0.0;
    for (std::size_t i = 0; i + 1 < tour.size(); ++i) {
        total += euclidean_distance(stops[tour[i]], stops[tour[i + 1]]);
    }
    total += euclidean_distance(stops[tour.back()], stops[tour.front()]);
    return total;
}
