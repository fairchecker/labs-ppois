#pragma once

#include <string>
#include <vector>

#include "logistics/constants.hpp"

#include "logistics/route_segment.hpp"

/**
 * @file route.hpp
 * @brief Route declaration.
 */

namespace logistics {

/**
 * @class Route
 * @brief Ordered sequence of segments with aggregate metrics.
 */
class Route {
    public:
    /**
     * @brief Creates an empty route.
     * @throws InvalidRouteException when the identifier is empty or the rate is negative.
     */
    Route(std::string id, double baseRatePerKm);

    /// @brief Returns the route identifier.
    const std::string& Id() const { return id_; }

    /// @brief Returns the segments in travel order.
    const std::vector<RouteSegment>& Segments() const { return segments_; }

    /// @brief Returns the base price per kilometre.
    double BaseRatePerKm() const { return baseRatePerKm_; }

    /**
     * @brief Appends a segment to the route.
     * @param segment segment to append.
     * @throws InvalidRouteException when the segment does not continue the route.
     */
    void AddSegment(const RouteSegment& segment);

    /// @brief Returns the sum of segment distances.
    double TotalDistanceKm() const;

    /// @brief Returns the sum of toll fees.
    double TotalTollCost() const;

    /**
     * @brief Estimated travel time at an average speed.
     * @param averageSpeedKmh speed in kilometres per hour.
     */
    double EstimatedMinutes(double averageSpeedKmh) const;

    /// @brief Checks whether the route is longer than kLongHaulThresholdKm.
    bool IsLongHaul() const;

    /// @brief Returns the number of segments.
    std::size_t SegmentCount() const { return segments_.size(); }

    /**
     * @brief Builds a one-line route description.
     * @return "id: N segments, D km".
     */
    std::string Describe() const;

    private:
    std::string id_;
    std::vector<RouteSegment> segments_;
    double baseRatePerKm_;
};

}  // namespace logistics
