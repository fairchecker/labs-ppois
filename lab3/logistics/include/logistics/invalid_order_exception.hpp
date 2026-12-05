#pragma once

#include <string>

#include "logistics/transport_exception.hpp"

namespace logistics {

/// @brief An order record or state transition is invalid.
class InvalidOrderException : public TransportException {
    public:
    explicit InvalidOrderException(const std::string& message);
};

}  // namespace logistics
