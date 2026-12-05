#include "logistics/tracking_service.hpp"

#include <utility>

#include "logistics/tracking_service.hpp"
#include "logistics/track_point.hpp"
#include "logistics/exceptions.hpp"

namespace logistics {

void TrackingService::Record(const TrackPoint& point) {
    tracks_[point.ShipmentId()].push_back(point);
}

const TrackPoint& TrackingService::Latest(const std::string& shipmentId) const {
    return History(shipmentId).back();
}

const std::vector<TrackPoint>& TrackingService::History(const std::string& shipmentId) const {
    const auto found = tracks_.find(shipmentId);
    if (found == tracks_.end() || found->second.empty()) {
        throw TrackingException("No tracking data for shipment " + shipmentId);
    }
    return found->second;
}

double TrackingService::DistanceTravelled(const std::string& shipmentId) const {
    const std::vector<TrackPoint>& points = History(shipmentId);
    double total = 0.0;
    for (std::size_t index = 1; index < points.size(); ++index) {
        total += points[index - 1].Position().DistanceTo(points[index].Position());
    }
    return total;
}

double TrackingService::AverageSpeedKmh(const std::string& shipmentId) const {
    const std::vector<TrackPoint>& points = History(shipmentId);
    double total = 0.0;
    for (const TrackPoint& point : points) {
        total += point.SpeedKmh();
    }
    return total / static_cast<double>(points.size());
}

bool TrackingService::IsStale(const std::string& shipmentId, int currentDay, int maxAgeDays) const {
    if (maxAgeDays < 0) {
        throw TrackingException("Maximum tracking age cannot be negative");
    }
    const int lastDay = Latest(shipmentId).Day();
    return currentDay - lastDay > maxAgeDays;
}

}  // namespace logistics
