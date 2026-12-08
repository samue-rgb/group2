#include "route_types.hpp"

#include <chrono>
#include <limits>
#include <vector>

RouteResult solve_nearest_neighbor(const std::vector<Stop>& stops) {
    using clock = std::chrono::steady_clock;
    const auto start = clock::now();

    RouteResult result;
    result.algorithm_name = "Nearest Neighbor";

    const int n = static_cast<int>(stops.size());
    if (n == 0) {
        return result;
    }
    if (n == 1) {
        result.tour = {0};
        result.total_distance = 0.0;
        const auto end = clock::now();
        result.elapsed_ms = std::chrono::duration<double, std::milli>(end - start).count();
        return result;
    }

    std::vector<bool> visited(n, false);
    result.tour.reserve(n);

    int current = 0;
    visited[current] = true;
    result.tour.push_back(current);

    for (int step = 1; step < n; ++step) {
        int best_next = -1;
        double best_dist = std::numeric_limits<double>::infinity();

        for (int candidate = 0; candidate < n; ++candidate) {
            if (!visited[candidate]) {
                const double d = euclidean_distance(stops[current], stops[candidate]);
                if (d < best_dist) {
                    best_dist = d;
                    best_next = candidate;
                }
            }
        }

        if (best_next == -1) {
            break;
        }
        visited[best_next] = true;
        result.tour.push_back(best_next);
        current = best_next;
    }

    result.total_distance = compute_tour_distance(stops, result.tour);

    const auto end = clock::now();
    result.elapsed_ms = std::chrono::duration<double, std::milli>(end - start).count();
    return result;
}
