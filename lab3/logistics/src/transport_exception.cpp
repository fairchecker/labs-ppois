#include "logistics/transport_exception.hpp"

namespace logistics {

TransportException::TransportException(const std::string& message) : std::runtime_error(message) {}

}  // namespace logistics
