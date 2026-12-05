#include "logistics/track_point.hpp"

#include <utility>

#include "logistics/track_point.hpp"
#include "logistics/tracking_service.hpp"
#include "logistics/exceptions.hpp"

namespace logistics {

namespace {

constexpr int kFirstHour = 0;

}  // namespace

TrackPoint::TrackPoint(std::string shipmentId, GeoPoint position, int day, int hour,
                       double speedKmh)
    : shipmentId_(std::move(shipmentId)),
      position_(position),
      day_(day),
      hour_(hour),
      speedKmh_(speedKmh) {
    if (shipmentId_.empty() || day_ < 0 || hour_ < kFirstHour || hour_ >= kHoursPerDay ||
        speedKmh_ < 0.0) {
        throw TrackingException("Tracking point has an invalid shipment, day, hour or speed");
    }
}

bool TrackPoint::IsSpeeding(double limitKmh) const {
    if (limitKmh < 0.0) {
        throw TrackingException("Speed limit cannot be negative");
    }
    return speedKmh_ > limitKmh;
}

bool TrackPoint::IsSameDay(int day) const { return day_ == day; }

std::string TrackPoint::Describe() const {
    return shipmentId_ + " at " + position_.Describe() + ", " + std::to_string(speedKmh_) + " km/h";
}

}  // namespace logistics
