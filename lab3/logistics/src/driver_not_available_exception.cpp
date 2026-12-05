#include "logistics/driver_not_available_exception.hpp"

namespace logistics {

DriverNotAvailableException::DriverNotAvailableException(const std::string& message) : TransportException(message) {}

}  // namespace logistics
