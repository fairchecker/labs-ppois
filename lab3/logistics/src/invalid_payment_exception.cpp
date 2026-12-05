#include "logistics/invalid_payment_exception.hpp"

namespace logistics {

InvalidPaymentException::InvalidPaymentException(const std::string& message) : TransportException(message) {}

}  // namespace logistics
