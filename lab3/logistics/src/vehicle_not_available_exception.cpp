#include "logistics/vehicle_not_available_exception.hpp"

namespace logistics {

VehicleNotAvailableException::VehicleNotAvailableException(const std::string& message) : TransportException(message) {}

}  // namespace logistics
