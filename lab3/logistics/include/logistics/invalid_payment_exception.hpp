#pragma once

#include <string>

#include "logistics/transport_exception.hpp"

namespace logistics {

/// @brief A payment cannot be applied to the invoice.
class InvalidPaymentException : public TransportException {
    public:
    explicit InvalidPaymentException(const std::string& message);
};

}  // namespace logistics
