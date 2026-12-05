#pragma once

#include <map>
#include <string>
#include <vector>

#include "logistics/constants.hpp"

#include "logistics/geo_point.hpp"

/**
 * @file track_point.hpp
 * @brief TrackPoint declaration.
 */

namespace logistics {

/**
 * @class TrackPoint
 * @brief One position report emitted by a vehicle.
 */
class TrackPoint {
    public:
    /**
     * @brief Creates a tracking point.
     * @throws TrackingException for an empty shipment identifier or invalid day, hour or speed.
     */
    TrackPoint(std::string shipmentId, GeoPoint position, int day, int hour, double speedKmh);

    /// @brief Returns the shipment identifier.
    const std::string& ShipmentId() const { return shipmentId_; }

    /// @brief Returns the geographic position.
    const GeoPoint& Position() const { return position_; }

    /// @brief Returns the day of the report.
    int Day() const { return day_; }

    /// @brief Returns the hour of the report.
    int Hour() const { return hour_; }

    /// @brief Returns the reported speed.
    double SpeedKmh() const { return speedKmh_; }

    /**
     * @brief Checks whether the point exceeds a speed limit.
     * @param limitKmh speed limit in km/h.
     */
    bool IsSpeeding(double limitKmh) const;

    /**
     * @brief Checks whether the point belongs to a day.
     * @param day calendar day.
     */
    bool IsSameDay(int day) const;

    /// @brief Builds a one-line tracking description.
    std::string Describe() const;

    private:
    std::string shipmentId_;
    GeoPoint position_;
    int day_;
    int hour_;
    double speedKmh_;
};

}  // namespace logistics
