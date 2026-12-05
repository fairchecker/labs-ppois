#include "logistics/route_segment.hpp"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <sstream>
#include <utility>

#include "logistics/route_segment.hpp"
#include "logistics/geo_point.hpp"
#include "logistics/address.hpp"
#include "logistics/route.hpp"
#include "logistics/exceptions.hpp"

namespace logistics {

namespace {

constexpr double kMinutesPerHour = 60.0;

constexpr int kDistancePrecision = 1;

}  // namespace

RouteSegment::RouteSegment(Address origin, Address destination, double distanceKm,
                           std::string roadType, double tollCost)
    : origin_(std::move(origin)),
      destination_(std::move(destination)),
      distanceKm_(distanceKm),
      roadType_(std::move(roadType)),
      tollCost_(tollCost) {
    if (distanceKm_ <= 0.0 || roadType_.empty() || tollCost_ < 0.0) {
        throw InvalidRouteException("Route segment has invalid distance, road type or toll");
    }
}

double RouteSegment::TravelMinutes(double averageSpeedKmh) const {
    if (averageSpeedKmh <= 0.0) {
        throw InvalidRouteException("Average speed must be positive");
    }
    const double hours = distanceKm_ / averageSpeedKmh;
    return hours * kMinutesPerHour;
}

std::string RouteSegment::Describe() const {
    std::ostringstream stream;
    stream << origin_.City() << " -> " << destination_.City() << ", " << std::fixed
           << std::setprecision(kDistancePrecision) << distanceKm_ << " km";
    return stream.str();
}

}  // namespace logistics
