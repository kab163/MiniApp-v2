#ifndef TSP_HELD_KARP_SOLVER_HPP
#define TSP_HELD_KARP_SOLVER_HPP

#include "TSPSolver.hpp"
#include "DistanceMatrix.hpp"

#ifdef USE_UMPIRE
#include "umpire/Allocator.hpp"
#endif

namespace tsp {

class HeldKarpSolver : public TSPSolver {
public:
    HeldKarpSolver();
    ~HeldKarpSolver() override;

    Tour solve(const std::vector<City>& cities) override;

private:
    // Flat arrays for efficiency
    double* dpFlat_;
    double** dp_;         // 2D access: dp[subset][lastCity]
    int* parentFlat_;
    int** parent_;        // For tour reconstruction

    int n_;              // Number of cities
    int numSubsets_;     // 2^n

#ifdef USE_UMPIRE
    umpire::Allocator dpAllocator_;  // Lightweight handle
#endif

    void allocateMemory(int numCities);
    void deallocateMemory();
    void initializeDP();
    void fillDPTable(const DistanceMatrix& distMatrix);
    Tour reconstructTour(const DistanceMatrix& distMatrix);

    // Utility functions
    bool isBitSet(int mask, int pos) const;
    int setBit(int mask, int pos) const;
    int clearBit(int mask, int pos) const;
};

} // namespace tsp

#endif
