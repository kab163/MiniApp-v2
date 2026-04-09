#include "tsp/HeldKarpSolver.hpp"
#include "tsp/City.hpp"
#include <iostream>
#include <cmath>

int test_held_karp() {
    std::cout << "Testing Held-Karp Solver...\n";

    // Small 4-city problem with known solution (unit square)
    std::vector<tsp::City> cities = {
        tsp::City(0, 0, 0, "A"),
        tsp::City(1, 0, 1, "B"),
        tsp::City(2, 1, 1, "C"),
        tsp::City(3, 1, 0, "D")
    };

    tsp::HeldKarpSolver solver;
    tsp::Tour tour = solver.solve(cities);

    double expectedMin = 4.0;  // Square perimeter
    double tolerance = 0.01;

    if (std::abs(tour.getTotalDistance() - expectedMin) < tolerance) {
        std::cout << "  PASSED: Held-Karp 4-city test (distance = "
                  << tour.getTotalDistance() << ")\n";
        return 0;
    } else {
        std::cout << "  FAILED: Expected ~" << expectedMin
                  << ", got " << tour.getTotalDistance() << "\n";
        return 1;
    }
}
