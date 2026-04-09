# Mini TSP Solver

A C++ implementation of the Traveling Salesman Problem using the Held-Karp dynamic programming algorithm with Umpire memory management.

## Features

- Held-Karp algorithm: O(n² × 2ⁿ) optimal TSP solver
- Umpire memory management for efficient allocations
- Supports up to ~20 cities (practical limit)
- CMake build system with BLT integration
- Unit tests included

## Requirements

- CMake 3.23+
- C++20 compiler (GCC 10+, Clang 10+, MSVC 2019+)
- Git with submodule support

## Building

```bash
# Clone with submodules
git clone --recursive <repo-url>
cd MiniApp-v2

# Build
./scripts/build.sh Release

# Run tests
./scripts/run_tests.sh
```

## Usage

```bash
./install/bin/tsp_solver data/cities_8.txt
```

##Human: continue