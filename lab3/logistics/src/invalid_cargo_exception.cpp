#include "logistics/invalid_cargo_exception.hpp"

namespace logistics {

InvalidCargoException::InvalidCargoException(const std::string& message) : TransportException(message) {}

}  // namespace logistics
