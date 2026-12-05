#pragma once

#include <string>

#include "logistics/transport_exception.hpp"

namespace logistics {

/// @brief A driver cannot take the requested assignment.
class DriverNotAvailableException : public TransportException {
    public:
    explicit DriverNotAvailableException(const std::string& message);
};

}  // namespace logistics
