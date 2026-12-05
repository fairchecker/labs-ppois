#include "logistics/invalid_shipment_exception.hpp"

namespace logistics {

InvalidShipmentException::InvalidShipmentException(const std::string& message) : TransportException(message) {}

}  // namespace logistics
