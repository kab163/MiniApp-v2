#ifndef TSP_UMPIRE_ALLOCATORS_HPP
#define TSP_UMPIRE_ALLOCATORS_HPP

#ifdef USE_UMPIRE
#include "umpire/Allocator.hpp"

namespace tsp {
namespace umpire_utils {

// Create QuickPool sized for problem
umpire::Allocator createDPTablePool(int numCities);

// Get HOST allocator
umpire::Allocator getHostAllocator();

// Memory statistics
void printMemoryStats();

} // namespace umpire_utils
} // namespace tsp

#endif
#endif
