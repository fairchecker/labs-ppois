#pragma once

#include <string>
#include <vector>

#include "logistics/constants.hpp"

#include "logistics/address.hpp"

/**
 * @file route_segment.hpp
 * @brief RouteSegment declaration.
 */

namespace logistics {

/**
 * @class RouteSegment
 * @brief One leg of a route between two addresses.
 */
class RouteSegment {
    public:
    /**
     * @brief Creates a route segment.
     * @throws InvalidRouteException for an empty address or non-positive distance.
     */
    RouteSegment(Address origin, Address destination, double distanceKm, std::string roadType,
                 double tollCost);

    /// @brief Returns the starting address.
    const Address& Origin() const { return origin_; }

    /// @brief Returns the destination address.
    const Address& Destination() const { return destination_; }

    /// @brief Returns the length in kilometres.
    double DistanceKm() const { return distanceKm_; }

    /// @brief Returns the road class, for example "highway".
    const std::string& RoadType() const { return roadType_; }

    /// @brief Returns the toll fee in currency units.
    double TollCost() const { return tollCost_; }

    /**
     * @brief Travel time at an average speed.
     * @param averageSpeedKmh speed in kilometres per hour, must be positive.
     * @throws InvalidRouteException when the speed is not positive.
     */
    double TravelMinutes(double averageSpeedKmh) const;

    /// @brief Checks whether the segment has a non-zero toll.
    bool IsTollRoad() const { return tollCost_ > 0.0; }

    /**
     * @brief Builds a one-line segment description.
     * @return "origin -> destination, N km".
     */
    std::string Describe() const;

    private:
    Address origin_;
    Address destination_;
    double distanceKm_;
    std::string roadType_;
    double tollCost_;
};

}  // namespace logistics
