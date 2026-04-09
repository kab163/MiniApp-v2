#ifndef TSP_CITY_HPP
#define TSP_CITY_HPP

#include <string>

namespace tsp {

struct City {
    int id;
    double x;
    double y;
    std::string name;

    City(int id, double x, double y, const std::string& name = "");

    // Euclidean distance
    double distanceTo(const City& other) const;
};

} // namespace tsp

#endif
