#pragma once

#include <string>

#include "logistics/transport_exception.hpp"

namespace logistics {

/// @brief An insurance claim violates its invariants.
class InsuranceClaimException : public TransportException {
    public:
    explicit InsuranceClaimException(const std::string& message);
};

}  // namespace logistics
