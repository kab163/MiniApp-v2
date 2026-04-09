#ifndef TSP_DISTANCE_MATRIX_HPP
#define TSP_DISTANCE_MATRIX_HPP

#include <vector>
#include "City.hpp"

#ifdef USE_UMPIRE
#include "umpire/Allocator.hpp"
#endif

namespace tsp {

class DistanceMatrix {
public:
    DistanceMatrix(const std::vector<City>& cities);
    ~DistanceMatrix();

    double getDistance(int from, int to) const;
    int size() const { return n_; }

private:
    int n_;
    double* data_;  // Flat array: data_[i*n + j]

#ifdef USE_UMPIRE
    umpire::Allocator allocator_;
#endif
};

} // namespace tsp

#endif
