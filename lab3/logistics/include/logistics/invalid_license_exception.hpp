#pragma once

#include <string>

#include "logistics/transport_exception.hpp"

namespace logistics {

/// @brief A driving license is malformed, expired or insufficient.
class InvalidLicenseException : public TransportException {
    public:
    explicit InvalidLicenseException(const std::string& message);
};

}  // namespace logistics
