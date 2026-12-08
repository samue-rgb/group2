# Delivery Route Optimization (C++17)

A C++17 logistics route optimizer comparing **Nearest Neighbor**, **Divide & Conquer TSP**, and **2-opt** refinement across synthetic delivery scenarios, with capacity-aware **multi-vehicle route partitioning**.

## Quick Start

```bash
make
./route_optimizer
make clean
```

## Project Structure

```text
├── Makefile
├── README.md
├── include/
│   ├── route_types.hpp
│   └── scenario_gen.hpp
└── src/
    ├── main.cpp
    ├── nearest_neighbor.cpp
    ├── divide_conquer_tsp.cpp
    ├── two_opt.cpp
    ├── scenario_gen.cpp
    └── multi_vehicle.cpp
```

## Team Contributions

| Member | Assigned Files | Contribution |
| :--- | :--- | :--- |
| Amanuel Genale | `include/route_types.hpp`, `Makefile` | Core data models, Euclidean distance helpers, and build setup |
| Bereket Abebaw| `src/nearest_neighbor.cpp` | Greedy nearest-neighbor baseline TSP solver |
| Mahider Asmamaw  | `src/divide_conquer_tsp.cpp` | Spatial divide-and-conquer TSP solver and tour merging |
| Mohammed Abdinasir| `src/two_opt.cpp` | 2-opt local search route refinement |
|  Samuel Wubalem | `include/scenario_gen.hpp`,`src/main.cpp`, `src/scenario_gen.cpp` | `UniformCity` and `ClusteredZones` scenario generators |
| Zelalem Adugna | `src/multi_vehicle.cpp` ,`README.md` | Capacity-constrained multi-vehicle route partitioning |

## Git Workflow

1. Create a feature branch from `main`: `git checkout -b feat/<module>`
2. Build and verify locally (`make && ./route_optimizer`), then clean binaries (`make clean`)
3. Commit only your assigned files and open a Pull Request to `main`