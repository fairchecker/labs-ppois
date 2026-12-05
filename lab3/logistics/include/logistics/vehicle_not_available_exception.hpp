#pragma once

#include <string>

#include "logistics/transport_exception.hpp"

namespace logistics {

/// @brief A vehicle cannot be used for the requested operation.
class VehicleNotAvailableException : public TransportException {
    public:
    explicit VehicleNotAvailableException(const std::string& message);
};

}  // namespace logistics
