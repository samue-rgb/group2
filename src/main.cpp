#include "route_types.hpp"
#include "scenario_gen.hpp"

#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

// Declarations implemented by Members 2, 3, 4, and 6
RouteResult solve_nearest_neighbor(const std::vector<Stop>& stops);
RouteResult solve_divide_and_conquer_tsp(const std::vector<Stop>& stops);
RouteResult improve_with_two_opt(const std::vector<Stop>& stops,
                                 const RouteResult& initial_result,
                                 int max_passes = 50);
std::vector<VehicleRoute> partition_into_vehicles(const std::vector<Stop>& stops,
                                                  const std::vector<int>& tour,
                                                  int num_vehicles,
                                                  double max_capacity);

int main() {
    const std::vector<ScenarioType> scenarios = {
        ScenarioType::UniformCity,
        ScenarioType::ClusteredZones
    };
    const std::vector<int> stop_counts = {60, 150, 300};

    std::cout << std::left
              << std::setw(16) << "Scenario"
              << std::setw(8) << "Stops"
              << std::setw(26) << "Algorithm"
              << std::setw(14) << "Distance"
              << std::setw(12) << "Time (ms)"
              << "\n";
    std::cout << std::string(78, '-') << "\n";

    for (ScenarioType type : scenarios) {
        for (int n : stop_counts) {
            const std::vector<Stop> stops = generate_scenario(type, n, 42);

            RouteResult nn = solve_nearest_neighbor(stops);
            RouteResult dnc = solve_divide_and_conquer_tsp(stops);
            RouteResult dnc_2opt = improve_with_two_opt(stops, dnc, 50);

            const std::vector<RouteResult> runs = {nn, dnc, dnc_2opt};
            for (const auto& r : runs) {
                std::cout << std::left
                          << std::setw(16) << scenario_name(type)
                          << std::setw(8) << n
                          << std::setw(26) << r.algorithm_name
                          << std::setw(14) << std::fixed << std::setprecision(2) << r.total_distance
                          << std::setw(12) << std::fixed << std::setprecision(3) << r.elapsed_ms
                          << "\n";
            }

            // Sample multi-vehicle split check on the refined D&C tour
            const auto vehicles = partition_into_vehicles(stops, dnc_2opt.tour, 3, 250.0);
            double fleet_dist = 0.0;
            for (const auto& v : vehicles) {
                fleet_dist += v.total_distance;
            }
            std::cout << "  -> Multi-vehicle (3 vans, cap 250) total route distance: "
                      << std::fixed << std::setprecision(2) << fleet_dist << "\n\n";
        }
    }

    return 0;
}
