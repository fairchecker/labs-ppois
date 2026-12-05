#include "logistics/vehicle_overload_exception.hpp"

namespace logistics {

VehicleOverloadException::VehicleOverloadException(const std::string& message) : TransportException(message) {}

}  // namespace logistics
