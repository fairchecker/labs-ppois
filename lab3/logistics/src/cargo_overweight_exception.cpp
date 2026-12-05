#include "logistics/cargo_overweight_exception.hpp"

namespace logistics {

CargoOverweightException::CargoOverweightException(const std::string& message) : TransportException(message) {}

}  // namespace logistics
