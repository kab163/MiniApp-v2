#include "tsp/Tour.hpp"
#include <iostream>

namespace tsp {

Tour::Tour() : totalDistance_(0.0) {}

Tour::Tour(const std::vector<int>& cityOrder)
    : cities_(cityOrder), totalDistance_(0.0) {}

void Tour::addCity(int cityId) {
    cities_.push_back(cityId);
}

void Tour::print() const {
    std::cout << "Tour: ";
    for (int cityId : cities_) {
        std::cout << cityId << " ";
    }
    std::cout << "\nTotal distance: " << totalDistance_ << "\n";
}

} // namespace tsp
