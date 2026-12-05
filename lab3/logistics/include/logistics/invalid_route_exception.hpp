#pragma once

#include <string>

#include "logistics/transport_exception.hpp"

namespace logistics {

/// @brief A route, segment or waypoint violates its invariants.
class InvalidRouteException : public TransportException {
    public:
    explicit InvalidRouteException(const std::string& message);
};

}  // namespace logistics
