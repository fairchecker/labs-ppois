#pragma once

#include <string>

#include "logistics/transport_exception.hpp"

namespace logistics {

/// @brief A tariff is malformed or missing for a cargo type.
class InvalidTariffException : public TransportException {
    public:
    explicit InvalidTariffException(const std::string& message);
};

}  // namespace logistics
