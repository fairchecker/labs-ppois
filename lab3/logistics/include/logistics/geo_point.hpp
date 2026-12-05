#pragma once

#include <string>
#include <vector>

#include "logistics/constants.hpp"

/**
 * @file geo_point.hpp
 * @brief GeoPoint declaration.
 */

namespace logistics {

/**
 * @class GeoPoint
 * @brief Geographic coordinate with distance calculations.
 */
class GeoPoint {
    public:
    /**
     * @brief Creates a coordinate.
     * @throws InvalidRouteException when a coordinate is out of range.
     */
    GeoPoint(double latitude, double longitude);

    /// @brief Returns the latitude in degrees.
    double Latitude() const { return latitude_; }

    /// @brief Returns the longitude in degrees.
    double Longitude() const { return longitude_; }

    /**
     * @brief Great-circle distance to another coordinate.
     * @param other target coordinate.
     * @return distance in kilometres.
     */
    double DistanceTo(const GeoPoint& other) const;

    /**
     * @brief Describes the coordinate with six decimal places.
     * @return "lat, lon" string.
     */
    std::string Describe() const;

    private:
    double latitude_;
    double longitude_;
};

}  // namespace logistics
