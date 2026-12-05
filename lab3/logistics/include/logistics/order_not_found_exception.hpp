#pragma once

#include <string>

#include "logistics/transport_exception.hpp"

namespace logistics {

/// @brief The requested order does not exist.
class OrderNotFoundException : public TransportException {
    public:
    explicit OrderNotFoundException(const std::string& message);
};

}  // namespace logistics
