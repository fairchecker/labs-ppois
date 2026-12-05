#include "logistics/geo_point.hpp"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <sstream>
#include <utility>

#include "logistics/geo_point.hpp"
#include "logistics/address.hpp"
#include "logistics/route_segment.hpp"
#include "logistics/route.hpp"
#include "logistics/exceptions.hpp"

namespace logistics {

namespace {

constexpr double kPi = 3.14159265358979323846;

constexpr double kHalfCircleDegrees = 180.0;

constexpr int kCoordinatePrecision = 6;

constexpr double kDegreesPerRadian = kHalfCircleDegrees / kPi;

double ToRadians(double degrees) { return degrees / kDegreesPerRadian; }

double SineSquared(double radians) {
    const double sine = std::sin(radians);
    return sine * sine;
}

}  // namespace

GeoPoint::GeoPoint(double latitude, double longitude) : latitude_(latitude), longitude_(longitude) {
    const bool latitudeValid = latitude >= kMinLatitude && latitude <= kMaxLatitude;
    const bool longitudeValid = longitude >= kMinLongitude && longitude <= kMaxLongitude;
    if (!latitudeValid || !longitudeValid) {
        throw InvalidRouteException("GeoPoint coordinates are out of range");
    }
}

double GeoPoint::DistanceTo(const GeoPoint& other) const {
    const double latitudeDelta = ToRadians(other.latitude_ - latitude_);
    const double longitudeDelta = ToRadians(other.longitude_ - longitude_);
    const double originLatitude = ToRadians(latitude_);
    const double targetLatitude = ToRadians(other.latitude_);
    const double haversine = SineSquared(latitudeDelta / 2.0) +
                             std::cos(originLatitude) * std::cos(targetLatitude) *
                                 SineSquared(longitudeDelta / 2.0);
    const double clamped = std::min(1.0, std::max(0.0, haversine));
    const double centralAngle = 2.0 * std::atan2(std::sqrt(clamped), std::sqrt(1.0 - clamped));
    return kEarthRadiusKm * centralAngle;
}

std::string GeoPoint::Describe() const {
    std::ostringstream stream;
    stream << std::fixed << std::setprecision(kCoordinatePrecision) << latitude_ << ", "
           << longitude_;
    return stream.str();
}

}  // namespace logistics
