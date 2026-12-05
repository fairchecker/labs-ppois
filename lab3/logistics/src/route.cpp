#include "logistics/route.hpp"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <sstream>
#include <utility>

#include "logistics/route.hpp"
#include "logistics/geo_point.hpp"
#include "logistics/address.hpp"
#include "logistics/route_segment.hpp"
#include "logistics/exceptions.hpp"

namespace logistics {

namespace {

constexpr double kMinutesPerHour = 60.0;

constexpr int kDistancePrecision = 1;

}  // namespace

Route::Route(std::string id, double baseRatePerKm) : id_(std::move(id)), baseRatePerKm_(baseRatePerKm) {
    if (id_.empty() || baseRatePerKm_ < 0.0) {
        throw InvalidRouteException("Route requires an identifier and a non-negative rate");
    }
}

void Route::AddSegment(const RouteSegment& segment) {
    if (!segments_.empty() && segments_.back().Destination().Format() != segment.Origin().Format()) {
        throw InvalidRouteException("Route segment does not continue the previous segment");
    }
    segments_.push_back(segment);
}

double Route::TotalDistanceKm() const {
    double total = 0.0;
    for (const RouteSegment& segment : segments_) {
        total += segment.DistanceKm();
    }
    return total;
}

double Route::TotalTollCost() const {
    double total = 0.0;
    for (const RouteSegment& segment : segments_) {
        total += segment.TollCost();
    }
    return total;
}

double Route::EstimatedMinutes(double averageSpeedKmh) const {
    if (averageSpeedKmh <= 0.0) {
        throw InvalidRouteException("Average speed must be positive");
    }
    return (TotalDistanceKm() / averageSpeedKmh) * kMinutesPerHour;
}

bool Route::IsLongHaul() const { return TotalDistanceKm() > kLongHaulThresholdKm; }

std::string Route::Describe() const {
    std::ostringstream stream;
    stream << id_ << ": " << segments_.size() << " segments, " << std::fixed
           << std::setprecision(kDistancePrecision) << TotalDistanceKm() << " km";
    return stream.str();
}

}  // namespace logistics
