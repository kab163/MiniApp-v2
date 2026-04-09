#ifndef TSP_SOLVER_HPP
#define TSP_SOLVER_HPP

#include <vector>
#include "City.hpp"
#include "Tour.hpp"

namespace tsp {

class TSPSolver {
public:
    virtual ~TSPSolver() = default;

    virtual Tour solve(const std::vector<City>& cities) = 0;
};

} // namespace tsp

#endif
