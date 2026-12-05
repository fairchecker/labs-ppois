#pragma once

#include <string>
#include <vector>

#include "logistics/constants.hpp"

#include "logistics/address.hpp"

/**
 * @file route_planner.hpp
 * @brief RoutePlanner declaration.
 */

namespace logistics {

/**
 * @class RoutePlanner
 * @brief Builds and orders a multi-stop route.
 */
class RoutePlanner {
    public:
    /**
     * @brief Creates a planner with an average speed.
     * @throws InvalidRouteException when the speed is not positive.
     */
    explicit RoutePlanner(double averageSpeedKmh);

    /// @brief Returns the planned waypoints.
    const std::vector<Address>& Waypoints() const { return waypoints_; }

    /// @brief Returns the assumed average speed.
    double AverageSpeedKmh() const { return averageSpeedKmh_; }

    /**
     * @brief Adds a waypoint to the route.
     * @param address waypoint address.
     */
    void AddWaypoint(const Address& address);

    /// @brief Returns the distance along the waypoints.
    double TotalDistanceKm() const;

    /// @brief Returns the estimated travel time in hours.
    double EstimatedHours() const;

    /**
     * @brief Orders waypoints greedily by nearest neighbour.
     * @return reordered copy starting with the first waypoint.
     */
    std::vector<Address> OptimizeOrder() const;

    private:
    std::size_t NearestUnvisited(std::size_t current, const std::vector<bool>& visited) const;

    std::vector<Address> waypoints_;
    double averageSpeedKmh_;
};

}  // namespace logistics
