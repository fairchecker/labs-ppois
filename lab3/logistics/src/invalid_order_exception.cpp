#include "logistics/invalid_order_exception.hpp"

namespace logistics {

InvalidOrderException::InvalidOrderException(const std::string& message) : TransportException(message) {}

}  // namespace logistics
