#include "logistics/invalid_route_exception.hpp"

namespace logistics {

InvalidRouteException::InvalidRouteException(const std::string& message) : TransportException(message) {}

}  // namespace logistics
