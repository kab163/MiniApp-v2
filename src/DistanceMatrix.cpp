#include "tsp/DistanceMatrix.hpp"
#include <cmath>

#ifdef USE_UMPIRE
#include "tsp/UmpireAllocators.hpp"
#endif

namespace tsp {

DistanceMatrix::DistanceMatrix(const std::vector<City>& cities)
    : n_(cities.size())
{
#ifdef USE_UMPIRE
    allocator_ = umpire_utils::getHostAllocator();
    data_ = static_cast<double*>(
        allocator_.allocate(n_ * n_ * sizeof(double))
    );
#else
    data_ = new double[n_ * n_];
#endif

    // Precompute distances
    for (int i = 0; i < n_; ++i) {
        for (int j = 0; j < n_; ++j) {
            data_[i * n_ + j] = cities[i].distanceTo(cities[j]);
        }
    }
}

DistanceMatrix::~DistanceMatrix() {
#ifdef USE_UMPIRE
    allocator_.deallocate(data_);
#else
    delete[] data_;
#endif
}

double DistanceMatrix::getDistance(int from, int to) const {
    return data_[from * n_ + to];
}

} // namespace tsp
