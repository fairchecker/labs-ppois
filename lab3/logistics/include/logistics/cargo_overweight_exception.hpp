#pragma once

#include <string>

#include "logistics/transport_exception.hpp"

namespace logistics {

/// @brief A cargo exceeds the allowed shipment weight.
class CargoOverweightException : public TransportException {
    public:
    explicit CargoOverweightException(const std::string& message);
};

}  // namespace logistics
