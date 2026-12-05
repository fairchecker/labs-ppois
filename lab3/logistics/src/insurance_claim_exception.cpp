#include "logistics/insurance_claim_exception.hpp"

namespace logistics {

InsuranceClaimException::InsuranceClaimException(const std::string& message) : TransportException(message) {}

}  // namespace logistics
