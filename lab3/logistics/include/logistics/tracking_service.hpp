#pragma once

#include <map>
#include <string>
#include <vector>

#include "logistics/constants.hpp"

#include "logistics/track_point.hpp"

/**
 * @file tracking_service.hpp
 * @brief TrackingService declaration.
 */

namespace logistics {

/**
 * @class TrackingService
 * @brief Stores tracking history per shipment.
 */
class TrackingService {
    public:
    /// @brief Creates an empty tracking service.
    TrackingService() = default;

    /**
     * @brief Appends a tracking point.
     * @param point point to store.
     */
    void Record(const TrackPoint& point);

    /**
     * @brief Returns the latest point of a shipment.
     * @throws TrackingException when the shipment has no points.
     */
    const TrackPoint& Latest(const std::string& shipmentId) const;

    /**
     * @brief Returns the full history of a shipment.
     * @throws TrackingException when the shipment has no points.
     */
    const std::vector<TrackPoint>& History(const std::string& shipmentId) const;

    /**
     * @brief Total distance travelled by a shipment.
     * @throws TrackingException when the shipment has no points.
     */
    double DistanceTravelled(const std::string& shipmentId) const;

    /**
     * @brief Average reported speed of a shipment.
     * @throws TrackingException when the shipment has no points.
     */
    double AverageSpeedKmh(const std::string& shipmentId) const;

    /**
     * @brief Checks whether tracking data has not been updated for too long.
     * @param shipmentId shipment to inspect.
     * @param currentDay current calendar day.
     * @param maxAgeDays maximum accepted age in days.
     * @throws TrackingException when the shipment has no points.
     */
    bool IsStale(const std::string& shipmentId, int currentDay, int maxAgeDays) const;

    /// @brief Returns the number of tracked shipments.
    std::size_t TrackedShipments() const { return tracks_.size(); }

    private:
    std::map<std::string, std::vector<TrackPoint>> tracks_;
};

}  // namespace logistics
