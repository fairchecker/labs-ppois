#include "logistics/tracking_exception.hpp"

namespace logistics {

TrackingException::TrackingException(const std::string& message) : TransportException(message) {}

}  // namespace logistics
