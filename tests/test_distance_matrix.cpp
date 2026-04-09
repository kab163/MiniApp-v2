#include "tsp/DistanceMatrix.hpp"
#include "tsp/City.hpp"
#include <iostream>
#include <cmath>

int test_distance_matrix() {
    std::cout << "Testing DistanceMatrix...\n";

    // Create simple cities
    std::vector<tsp::City> cities = {
        tsp::City(0, 0, 0, "A"),
        tsp::City(1, 3, 4, "B")  // Distance should be 5
    };

    tsp::DistanceMatrix distMatrix(cities);

    double dist = distMatrix.getDistance(0, 1);
    double expected = 5.0;
    double tolerance = 0.01;

    if (std::abs(dist - expected) < tolerance) {
        std::cout << "  PASSED: DistanceMatrix test\n";
        return 0;
    } else {
        std::cout << "  FAILED: Expected " << expected
                  << ", got " << dist << "\n";
        return 1;
    }
}
