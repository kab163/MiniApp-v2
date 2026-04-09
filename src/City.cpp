#include "tsp/City.hpp"
#include <cmath>

namespace tsp {

City::City(int id, double x, double y, const std::string& name)
    : id(id), x(x), y(y), name(name) {}

double City::distanceTo(const City& other) const {
    double dx = x - other.x;
    double dy = y - other.y;
    return std::sqrt(dx * dx + dy * dy);
}

} // namespace tsp
