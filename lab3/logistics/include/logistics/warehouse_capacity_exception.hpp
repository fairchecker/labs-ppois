#pragma once

#include <string>

#include "logistics/transport_exception.hpp"

namespace logistics {

/// @brief A warehouse has no free capacity.
class WarehouseCapacityException : public TransportException {
    public:
    explicit WarehouseCapacityException(const std::string& message);
};

}  // namespace logistics
