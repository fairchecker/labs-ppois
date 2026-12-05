#pragma once

#include <string>

#include "logistics/transport_exception.hpp"

namespace logistics {

/// @brief A vehicle would exceed its weight or volume limit.
class VehicleOverloadException : public TransportException {
    public:
    explicit VehicleOverloadException(const std::string& message);
};

}  // namespace logistics
