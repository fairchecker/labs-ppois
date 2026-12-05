#pragma once

#include <string>

#include "logistics/transport_exception.hpp"

namespace logistics {

/// @brief An account has insufficient funds for the operation.
class InsufficientFundsException : public TransportException {
    public:
    explicit InsufficientFundsException(const std::string& message);
};

}  // namespace logistics
