#include "route_types.hpp"

#include <algorithm>
#include <chrono>
#include <vector>

RouteResult improve_with_two_opt(const std::vector<Stop>& stops,
                                 const RouteResult& initial_result,
                                 int max_passes) {
    using clock = std::chrono::steady_clock;
    const auto start = clock::now();

    RouteResult improved;
    improved.algorithm_name = initial_result.algorithm_name + " + 2-opt";
    improved.tour = initial_result.tour;

    const int n = static_cast<int>(improved.tour.size());
    if (n < 4 || stops.empty()) {
        improved.total_distance = compute_tour_distance(stops, improved.tour);
        const auto end = clock::now();
        improved.elapsed_ms = std::chrono::duration<double, std::milli>(end - start).count();
        return improved;
    }

    bool any_improvement = true;
    int pass = 0;

    while (any_improvement && (max_passes <= 0 || pass < max_passes)) {
        any_improvement = false;
        ++pass;

        for (int i = 0; i < n - 1; ++i) {
            const int a = improved.tour[i];
            const int b = improved.tour[i + 1];
            const double ab = euclidean_distance(stops[a], stops[b]);

            for (int k = i + 2; k < n; ++k) {
                // Avoid breaking the wrap-around depot edge when i == 0 and k == n - 1
                if (i == 0 && k == n - 1) {
                    continue;
                }

                const int c = improved.tour[k];
                const int d = improved.tour[(k + 1) % n];

                const double cd = euclidean_distance(stops[c], stops[d]);
                const double ac = euclidean_distance(stops[a], stops[c]);
                const double bd = euclidean_distance(stops[b], stops[d]);

                if (ac + bd + 1e-9 < ab + cd) {
                    std::reverse(improved.tour.begin() + i + 1, improved.tour.begin() + k + 1);
                    any_improvement = true;
                }
            }
        }
    }

    auto depot_it = std::find(improved.tour.begin(), improved.tour.end(), 0);
    if (depot_it != improved.tour.end() && depot_it != improved.tour.begin()) {
        std::rotate(improved.tour.begin(), depot_it, improved.tour.end());
    }

    improved.total_distance = compute_tour_distance(stops, improved.tour);

    const auto end = clock::now();
    improved.elapsed_ms = std::chrono::duration<double, std::milli>(end - start).count();
    return improved;
}
