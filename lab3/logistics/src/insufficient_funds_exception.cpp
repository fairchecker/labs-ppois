#include "logistics/insufficient_funds_exception.hpp"

namespace logistics {

InsufficientFundsException::InsufficientFundsException(const std::string& message) : TransportException(message) {}

}  // namespace logistics
