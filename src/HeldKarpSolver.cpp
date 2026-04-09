#include "tsp/HeldKarpSolver.hpp"
#include <limits>
#include <algorithm>

#ifdef USE_UMPIRE
#include "tsp/UmpireAllocators.hpp"
#endif

namespace tsp {

HeldKarpSolver::HeldKarpSolver()
    : dpFlat_(nullptr), dp_(nullptr), parentFlat_(nullptr), parent_(nullptr),
      n_(0), numSubsets_(0)
{
#ifdef USE_UMPIRE
    // Allocator will be initialized in allocateMemory
#endif
}

void HeldKarpSolver::allocateMemory(int numCities) {
    n_ = numCities;
    numSubsets_ = 1 << n_;  // 2^n

#ifdef USE_UMPIRE
    dpAllocator_ = umpire_utils::createDPTablePool(n_);

    // Allocate flat DP array
    dpFlat_ = static_cast<double*>(
        dpAllocator_.allocate(numSubsets_ * n_ * sizeof(double))
    );

    // Allocate pointer array for 2D access
    dp_ = static_cast<double**>(
        dpAllocator_.allocate(numSubsets_ * sizeof(double*))
    );

    // Set up 2D indexing
    for (int i = 0; i < numSubsets_; ++i) {
        dp_[i] = &dpFlat_[i * n_];
    }

    // Same pattern for parent table
    parentFlat_ = static_cast<int*>(
        dpAllocator_.allocate(numSubsets_ * n_ * sizeof(int))
    );

    parent_ = static_cast<int**>(
        dpAllocator_.allocate(numSubsets_ * sizeof(int*))
    );

    for (int i = 0; i < numSubsets_; ++i) {
        parent_[i] = &parentFlat_[i * n_];
    }
#else
    // Standard allocation
    dpFlat_ = new double[numSubsets_ * n_];
    dp_ = new double*[numSubsets_];
    for (int i = 0; i < numSubsets_; ++i) {
        dp_[i] = &dpFlat_[i * n_];
    }

    parentFlat_ = new int[numSubsets_ * n_];
    parent_ = new int*[numSubsets_];
    for (int i = 0; i < numSubsets_; ++i) {
        parent_[i] = &parentFlat_[i * n_];
    }
#endif
}

void HeldKarpSolver::deallocateMemory() {
#ifdef USE_UMPIRE
    if (dp_) {
        dpAllocator_.deallocate(dpFlat_);
        dpAllocator_.deallocate(dp_);
    }
    if (parent_) {
        dpAllocator_.deallocate(parentFlat_);
        dpAllocator_.deallocate(parent_);
    }
#else
    delete[] dpFlat_;
    delete[] dp_;
    delete[] parentFlat_;
    delete[] parent_;
#endif

    dpFlat_ = nullptr;
    dp_ = nullptr;
    parentFlat_ = nullptr;
    parent_ = nullptr;
}

HeldKarpSolver::~HeldKarpSolver() {
    if (dpFlat_ != nullptr) {
        deallocateMemory();
    }
}

Tour HeldKarpSolver::solve(const std::vector<City>& cities) {
    DistanceMatrix distMatrix(cities);

    allocateMemory(cities.size());
    initializeDP();
    fillDPTable(distMatrix);
    Tour result = reconstructTour(distMatrix);
    deallocateMemory();

    return result;
}

void HeldKarpSolver::initializeDP() {
    const double INF = std::numeric_limits<double>::infinity();

    // Initialize all to infinity
    for (int mask = 0; mask < numSubsets_; ++mask) {
        for (int i = 0; i < n_; ++i) {
            dp_[mask][i] = INF;
            parent_[mask][i] = -1;
        }
    }

    // Base case: start at city 0
    dp_[1][0] = 0.0;  // Mask = 1 means only city 0 visited
}

void HeldKarpSolver::fillDPTable(const DistanceMatrix& distMatrix) {
    // Iterate through all subsets in increasing size
    for (int mask = 1; mask < numSubsets_; ++mask) {
        // For each city i in the subset
        for (int i = 0; i < n_; ++i) {
            if (!isBitSet(mask, i)) continue;

            // Previous subset without city i
            int prevMask = clearBit(mask, i);
            if (prevMask == 0) continue;  // Skip if no previous subset

            // Try all possible previous cities k
            for (int k = 0; k < n_; ++k) {
                if (!isBitSet(prevMask, k)) continue;

                double newCost = dp_[prevMask][k] + distMatrix.getDistance(k, i);
                if (newCost < dp_[mask][i]) {
                    dp_[mask][i] = newCost;
                    parent_[mask][i] = k;
                }
            }
        }
    }
}

Tour HeldKarpSolver::reconstructTour(const DistanceMatrix& distMatrix) {
    // Find minimum cost ending at any city
    int fullMask = numSubsets_ - 1;
    double minCost = std::numeric_limits<double>::infinity();
    int lastCity = -1;

    for (int i = 1; i < n_; ++i) {
        double cost = dp_[fullMask][i] + distMatrix.getDistance(i, 0);
        if (cost < minCost) {
            minCost = cost;
            lastCity = i;
        }
    }

    // Reconstruct path
    std::vector<int> path;
    int mask = fullMask;
    int city = lastCity;

    while (city != -1 && city != 0) {
        path.push_back(city);
        int prevCity = parent_[mask][city];
        mask = clearBit(mask, city);
        city = prevCity;
    }

    path.push_back(0);  // Add start city
    std::reverse(path.begin(), path.end());
    path.push_back(0);  // Return to start

    Tour tour(path);
    tour.setTotalDistance(minCost);

    return tour;
}

// Utility functions
bool HeldKarpSolver::isBitSet(int mask, int pos) const {
    return (mask & (1 << pos)) != 0;
}

int HeldKarpSolver::setBit(int mask, int pos) const {
    return mask | (1 << pos);
}

int HeldKarpSolver::clearBit(int mask, int pos) const {
    return mask & ~(1 << pos);
}

} // namespace tsp
