#ifdef USE_UMPIRE

#include "tsp/UmpireAllocators.hpp"
#include "umpire/ResourceManager.hpp"
#include "umpire/strategy/QuickPool.hpp"
#include <iostream>

namespace tsp {
namespace umpire_utils {

umpire::Allocator createDPTablePool(int numCities) {
    auto& rm = umpire::ResourceManager::getInstance();

    // Calculate size needed
    int numSubsets = 1 << numCities;
    size_t dpSize = numSubsets * numCities * sizeof(double);
    size_t parentSize = numSubsets * numCities * sizeof(int);
    size_t poolSize = (dpSize + parentSize) * 1.2;  // 20% overhead

    auto host = rm.getAllocator("HOST");

    // Unique pool name (static counter)
    static int counter = 0;
    std::string poolName = "TSP_DP_POOL_" + std::to_string(counter++);

    return rm.makeAllocator<umpire::strategy::QuickPool>(
        poolName, host, poolSize
    );
}

umpire::Allocator getHostAllocator() {
    auto& rm = umpire::ResourceManager::getInstance();
    return rm.getAllocator("HOST");
}

void printMemoryStats() {
    auto& rm = umpire::ResourceManager::getInstance();

    std::cout << "\n=== Umpire Memory Statistics ===\n";

    auto printAllocStats = [&](const std::string& name) {
        try {
            auto alloc = rm.getAllocator(name);
            std::cout << name << ":\n";
            std::cout << "  Current size: " << alloc.getCurrentSize() << " bytes\n";
            std::cout << "  High watermark: " << alloc.getHighWatermark() << " bytes\n";
        } catch (...) {
            // Allocator may not exist
        }
    };

    printAllocStats("HOST");

    // Print all DP pools that may have been created
    for (int i = 0; i < 10; ++i) {
        std::string poolName = "TSP_DP_POOL_" + std::to_string(i);
        printAllocStats(poolName);
    }

    std::cout << "================================\n\n";
}

} // namespace umpire_utils
} // namespace tsp

#endif // USE_UMPIRE
