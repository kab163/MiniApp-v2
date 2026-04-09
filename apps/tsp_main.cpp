#include <iostream>
#include <fstream>
#include <vector>
#include <chrono>
#include "tsp/HeldKarpSolver.hpp"
#include "tsp/City.hpp"

#ifdef USE_UMPIRE
#include "tsp/UmpireAllocators.hpp"
#endif

std::vector<tsp::City> loadCities(const std::string& filename) {
    std::vector<tsp::City> cities;
    std::ifstream file(filename);

    if (!file.is_open()) {
        std::cerr << "Error: Cannot open file " << filename << "\n";
        return cities;
    }

    int id;
    double x, y;
    std::string name;

    while (file >> id >> x >> y) {
        std::getline(file, name);  // Rest of line as name
        // Trim leading whitespace from name
        size_t start = name.find_first_not_of(" \t");
        if (start != std::string::npos) {
            name = name.substr(start);
        }
        cities.emplace_back(id, x, y, name);
    }

    return cities;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <cities_file>\n";
        return 1;
    }

    std::string filename = argv[1];

    std::cout << "=== Mini TSP Solver (Held-Karp Algorithm) ===\n";
    std::cout << "Loading cities from: " << filename << "\n\n";

#ifdef USE_UMPIRE
    std::cout << "Umpire memory management: ENABLED\n";
#else
    std::cout << "Umpire memory management: DISABLED\n";
#endif

    // Load cities
    auto cities = loadCities(filename);
    if (cities.empty()) {
        std::cerr << "Error: No cities loaded.\n";
        return 1;
    }

    std::cout << "Number of cities: " << cities.size() << "\n";
    std::cout << "State space size: 2^" << cities.size()
              << " = " << (1 << cities.size()) << " subsets\n\n";

    if (cities.size() > 20) {
        std::cerr << "Warning: Problem size too large (n > 20). "
                  << "Held-Karp may take excessive time/memory.\n";
        return 1;
    }

    // Solve TSP
    std::cout << "Solving TSP with Held-Karp algorithm...\n";
    auto startTime = std::chrono::high_resolution_clock::now();

    tsp::HeldKarpSolver solver;
    tsp::Tour tour = solver.solve(cities);

    auto endTime = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(
        endTime - startTime
    ).count();

    // Results
    std::cout << "\n=== Solution ===\n";
    std::cout << "Optimal tour distance: " << tour.getTotalDistance() << "\n";
    std::cout << "Tour order: ";
    for (int cityId : tour.getCities()) {
        std::cout << cityId << " ";
    }
    std::cout << "\n";
    std::cout << "Computation time: " << duration << " ms\n\n";

#ifdef USE_UMPIRE
    tsp::umpire_utils::printMemoryStats();
#endif

    return 0;
}
