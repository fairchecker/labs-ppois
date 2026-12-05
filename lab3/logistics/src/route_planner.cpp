#include "logistics/route_planner.hpp"

#include <algorithm>
#include <utility>

#include "logistics/route_planner.hpp"
#include "logistics/notification.hpp"
#include "logistics/service_quality_monitor.hpp"
#include "logistics/incident_report.hpp"
#include "logistics/exceptions.hpp"

namespace logistics {

RoutePlanner::RoutePlanner(double averageSpeedKmh) : averageSpeedKmh_(averageSpeedKmh) {
    if (averageSpeedKmh_ <= 0.0) {
        throw InvalidRouteException("Route planner speed must be positive");
    }
}

void RoutePlanner::AddWaypoint(const Address& address) { waypoints_.push_back(address); }

double RoutePlanner::TotalDistanceKm() const {
    double total = 0.0;
    for (std::size_t index = 1; index < waypoints_.size(); ++index) {
        total += waypoints_[index - 1].DistanceTo(waypoints_[index]);
    }
    return total;
}

double RoutePlanner::EstimatedHours() const { return TotalDistanceKm() / averageSpeedKmh_; }

std::vector<Address> RoutePlanner::OptimizeOrder() const {
    if (waypoints_.size() < 2) {
        return waypoints_;
    }
    std::vector<Address> ordered;
    std::vector<bool> visited(waypoints_.size(), false);
    std::size_t current = 0;
    visited[current] = true;
    ordered.push_back(waypoints_[current]);
    while (ordered.size() < waypoints_.size()) {
        current = NearestUnvisited(current, visited);
        visited[current] = true;
        ordered.push_back(waypoints_[current]);
    }
    return ordered;
}

std::size_t RoutePlanner::NearestUnvisited(std::size_t current,
                                           const std::vector<bool>& visited) const {
    std::size_t best = current;
    double bestDistance = 0.0;
    for (std::size_t index = 0; index < waypoints_.size(); ++index) {
        if (visited[index]) {
            continue;
        }
        const double distance = waypoints_[current].DistanceTo(waypoints_[index]);
        if (best == current || distance < bestDistance) {
            best = index;
            bestDistance = distance;
        }
    }
    return best;
}

}  // namespace logistics
