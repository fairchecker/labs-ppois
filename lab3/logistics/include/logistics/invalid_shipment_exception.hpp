#pragma once

#include <string>

#include "logistics/transport_exception.hpp"

namespace logistics {

/// @brief A shipment record or transition is invalid.
class InvalidShipmentException : public TransportException {
    public:
    explicit InvalidShipmentException(const std::string& message);
};

}  // namespace logistics
