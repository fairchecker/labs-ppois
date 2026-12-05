#pragma once

#include <string>

#include "logistics/transport_exception.hpp"

namespace logistics {

/// @brief A cargo record is malformed.
class InvalidCargoException : public TransportException {
    public:
    explicit InvalidCargoException(const std::string& message);
};

}  // namespace logistics
