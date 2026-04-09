#ifndef TSP_TOUR_HPP
#define TSP_TOUR_HPP

#include <vector>

namespace tsp {

class Tour {
public:
    Tour();
    explicit Tour(const std::vector<int>& cityOrder);

    void addCity(int cityId);
    const std::vector<int>& getCities() const { return cities_; }
    double getTotalDistance() const { return totalDistance_; }
    void setTotalDistance(double dist) { totalDistance_ = dist; }

    void print() const;

private:
    std::vector<int> cities_;
    double totalDistance_;
};

} // namespace tsp

#endif
