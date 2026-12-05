#include "logistics/address.hpp"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <sstream>
#include <utility>

#include "logistics/address.hpp"
#include "logistics/geo_point.hpp"
#include "logistics/route_segment.hpp"
#include "logistics/route.hpp"
#include "logistics/exceptions.hpp"

namespace logistics {

Address::Address(std::string street, std::string city, std::string postalCode, GeoPoint location)
    : street_(std::move(street)),
      city_(std::move(city)),
      postalCode_(std::move(postalCode)),
      location_(location) {
    if (street_.empty() || city_.empty() || postalCode_.empty()) {
        throw InvalidRouteException("Address requires street, city and postal code");
    }
}

std::string Address::Format() const { return street_ + ", " + city_ + " " + postalCode_; }

bool Address::IsSameCity(const Address& other) const { return city_ == other.city_; }

double Address::DistanceTo(const Address& other) const { return location_.DistanceTo(other.location_); }

}  // namespace logistics
