#include <iostream>

#ifdef USE_UMPIRE
#include "tsp/UmpireAllocators.hpp"
#include "umpire/ResourceManager.hpp"

int test_umpire_integration() {
    std::cout << "Testing Umpire Integration...\n";

    try {
        // Test getting HOST allocator
        auto host = tsp::umpire_utils::getHostAllocator();

        // Test creating a DP table pool
        auto pool = tsp::umpire_utils::createDPTablePool(8);

        // Allocate some memory
        void* ptr = pool.allocate(1024);
        pool.deallocate(ptr);

        std::cout << "  PASSED: Umpire integration test\n";
        return 0;
    } catch (const std::exception& e) {
        std::cout << "  FAILED: " << e.what() << "\n";
        return 1;
    }
}
#else
int test_umpire_integration() {
    std::cout << "Testing Umpire Integration...\n";
    std::cout << "  SKIPPED: Umpire not enabled\n";
    return 0;
}
#endif
