#pragma once

#include <string>

#include "logistics/transport_exception.hpp"

namespace logistics {

/// @brief A client record is malformed or the credit limit is exceeded.
class InvalidClientException : public TransportException {
    public:
    explicit InvalidClientException(const std::string& message);
};

}  // namespace logistics
