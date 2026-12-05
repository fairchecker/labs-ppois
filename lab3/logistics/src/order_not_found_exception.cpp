#include "logistics/order_not_found_exception.hpp"

namespace logistics {

OrderNotFoundException::OrderNotFoundException(const std::string& message) : TransportException(message) {}

}  // namespace logistics
