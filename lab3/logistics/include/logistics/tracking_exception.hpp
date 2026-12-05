#pragma once

#include <string>

#include "logistics/transport_exception.hpp"

namespace logistics {

/// @brief Tracking data is missing or malformed.
class TrackingException : public TransportException {
    public:
    explicit TrackingException(const std::string& message);
};

}  // namespace logistics
