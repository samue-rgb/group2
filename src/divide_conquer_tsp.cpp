#include "route_types.hpp"

#include <algorithm>
#include <chrono>
#include <limits>
#include <vector>

namespace {

std::vector<int> solve_small_group(const std::vector<Stop>& stops, const std::vector<int>& indices) {
    if (indices.size() <= 2) {
        return indices;
    }

    std::vector<int> tour;
    tour.reserve(indices.size());
    std::vector<bool> used(indices.size(), false);

    // Start from the index with smallest id if present, otherwise first item
    int current_pos = 0;
    for (std::size_t i = 1; i < indices.size(); ++i) {
        if (stops[indices[i]].id < stops[indices[current_pos]].id) {
            current_pos = static_cast<int>(i);
        }
    }

    used[current_pos] = true;
    tour.push_back(indices[current_pos]);

    for (std::size_t step = 1; step < indices.size(); ++step) {
        int best_pos = -1;
        double best_dist = std::numeric_limits<double>::infinity();
        for (std::size_t cand = 0; cand < indices.size(); ++cand) {
            if (!used[cand]) {
                const double d = euclidean_distance(stops[indices[current_pos]], stops[indices[cand]]);
                if (d < best_dist) {
                    best_dist = d;
                    best_pos = static_cast<int>(cand);
                }
            }
        }
        used[best_pos] = true;
        tour.push_back(indices[best_pos]);
        current_pos = best_pos;
    }

    return tour;
}

std::vector<int> merge_tours(const std::vector<Stop>& stops,
                             std::vector<int> left_tour,
                             const std::vector<int>& right_tour) {
    if (left_tour.empty()) {
        return right_tour;
    }
    if (right_tour.empty()) {
        return left_tour;
    }

    for (int node : right_tour) {
        if (left_tour.size() == 1) {
            left_tour.push_back(node);
            continue;
        }

        std::size_t best_pos = left_tour.size();
        double best_delta = std::numeric_limits<double>::infinity();

        
        for (std::size_t i = 0; i < left_tour.size(); ++i) {
            const int a = left_tour[i];
            const int b = left_tour[(i + 1) % left_tour.size()];
            const double old_edge = euclidean_distance(stops[a], stops[b]);
            const double new_edges = euclidean_distance(stops[a], stops[node]) +
                                   euclidean_distance(stops[node], stops[b]);
            const double delta = new_edges - old_edge;
            if (delta < best_delta) {
                best_delta = delta;
                best_pos = i + 1;
            }
        }

        left_tour.insert(left_tour.begin() + static_cast<long>(best_pos), node);
    }

    return left_tour;
}

std::vector<int> dnc_recursive(const std::vector<Stop>& stops, std::vector<int> indices) {
    constexpr std::size_t LEAF_THRESHOLD = 6;
    if (indices.size() <= LEAF_THRESHOLD) {
        return solve_small_group(stops, indices);
    }

    double min_x = stops[indices[0]].x, max_x = min_x;
    double min_y = stops[indices[0]].y, max_y = min_y;
    for (int idx : indices) {
        min_x = std::min(min_x, stops[idx].x);
        max_x = std::max(max_x, stops[idx].x);
        min_y = std::min(min_y, stops[idx].y);
        max_y = std::max(max_y, stops[idx].y);
    }

    const bool split_by_x = (max_x - min_x) >= (max_y - min_y);
    std::sort(indices.begin(), indices.end(), [&](int a, int b) {
        return split_by_x ? (stops[a].x < stops[b].x) : (stops[a].y < stops[b].y);
    });

    const std::size_t mid = indices.size() / 2;
    std::vector<int> left_indices(indices.begin(), indices.begin() + static_cast<long>(mid));
    std::vector<int> right_indices(indices.begin() + static_cast<long>(mid), indices.end());

    std::vector<int> left_tour = dnc_recursive(stops, std::move(left_indices));
    std::vector<int> right_tour = dnc_recursive(stops, std::move(right_indices));

    return merge_tours(stops, std::move(left_tour), right_tour);
}

void rotate_tour_to_depot(std::vector<int>& tour) {
    auto it = std::find(tour.begin(), tour.end(), 0);
    if (it != tour.end() && it != tour.begin()) {
        std::rotate(tour.begin(), it, tour.end());
    }
}

} // namespace 

RouteResult solve_divide_and_conquer_tsp(const std::vector<Stop>& stops) {
    using clock = std::chrono::steady_clock;
    const auto start = clock::now();

    RouteResult result;
    result.algorithm_name = "Divide & Conquer";

    if (stops.empty()) {
        return result;
    }

    std::vector<int> all_indices(stops.size());
    for (std::size_t i = 0; i < stops.size(); ++i) {
        all_indices[i] = static_cast<int>(i);
    }

    result.tour = dnc_recursive(stops, std::move(all_indices));
    rotate_tour_to_depot(result.tour);
    result.total_distance = compute_tour_distance(stops, result.tour);

    const auto end = clock::now();
    result.elapsed_ms = std::chrono::duration<double, std::milli>(end - start).count();
    return result;
}
