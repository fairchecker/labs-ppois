#include "logistics/invalid_vehicle_exception.hpp"

namespace logistics {

InvalidVehicleException::InvalidVehicleException(const std::string& message) : TransportException(message) {}

}  // namespace logistics
