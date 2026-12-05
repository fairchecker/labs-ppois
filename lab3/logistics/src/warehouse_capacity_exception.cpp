#include "logistics/warehouse_capacity_exception.hpp"

namespace logistics {

WarehouseCapacityException::WarehouseCapacityException(const std::string& message) : TransportException(message) {}

}  // namespace logistics
