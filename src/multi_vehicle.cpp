#include "route_types.hpp"

#include <vector>

namespace {

double compute_open_or_depot_loop(const std::vector<Stop>& stops, const std::vector<int>& segment) {
    if (segment.empty() || stops.empty()) {
        return 0.0;
    }

    double dist = euclidean_distance(stops[0], stops[segment.front()]);
    for (std::size_t i = 0; i + 1 < segment.size(); ++i) {
        dist += euclidean_distance(stops[segment[i]], stops[segment[i + 1]]);
    }
    dist += euclidean_distance(stops[segment.back()], stops[0]);
    return dist;
}

} // namespace

std::vector<VehicleRoute> partition_into_vehicles(const std::vector<Stop>& stops,
                                                  const std::vector<int>& tour,
                                                  int num_vehicles,
                                                  double max_capacity) {
    std::vector<VehicleRoute> routes;
    if (stops.empty() || tour.empty() || num_vehicles <= 0) {
        return routes;
    }

    const double effective_cap = (max_capacity > 0.0) ? max_capacity : 1e9;

    // Collect non-depot stops in tour order
    std::vector<int> deliveries;
    deliveries.reserve(tour.size());
    for (int idx : tour) {
        if (idx > 0 && idx < static_cast<int>(stops.size())) {
            deliveries.push_back(idx);
        }
    }

    routes.resize(static_cast<std::size_t>(num_vehicles));
    for (int v = 0; v < num_vehicles; ++v) {
        routes[static_cast<std::size_t>(v)].vehicle_id = v + 1;
    }

    std::size_t v_idx = 0;
    for (int stop_idx : deliveries) {
        const double stop_demand = std::max(0.0, stops[stop_idx].demand);

        // Move to next vehicle if adding this stop exceeds capacity and other vehicles remain
        if (v_idx + 1 < routes.size() &&
            !routes[v_idx].stops.empty() &&
            routes[v_idx].total_load + stop_demand > effective_cap) {
            ++v_idx;
        }

        routes[v_idx].stops.push_back(stop_idx);
        routes[v_idx].total_load += stop_demand;
    }

    for (auto& route : routes) {
        route.total_distance = compute_open_or_depot_loop(stops, route.stops);
    }

    return routes;
}
