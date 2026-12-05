#pragma once

#include <string>

#include "logistics/transport_exception.hpp"

namespace logistics {

/// @brief A vehicle record is malformed.
class InvalidVehicleException : public TransportException {
    public:
    explicit InvalidVehicleException(const std::string& message);
};

}  // namespace logistics
