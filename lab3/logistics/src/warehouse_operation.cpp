#include "logistics/warehouse_operation.hpp"

#include <algorithm>
#include <utility>

#include "logistics/warehouse_operation.hpp"
#include "logistics/warehouse.hpp"
#include "logistics/storage_zone.hpp"
#include "logistics/rack.hpp"
#include "logistics/inventory_record.hpp"
#include "logistics/exceptions.hpp"

namespace logistics {

WarehouseOperation::WarehouseOperation(std::string id, std::string warehouseId,
                                       WarehouseOperationKind kind, std::string cargoId, int units,
                                       int day)
    : id_(std::move(id)),
      warehouseId_(std::move(warehouseId)),
      kind_(kind),
      cargoId_(std::move(cargoId)),
      units_(units),
      day_(day) {
    if (id_.empty() || warehouseId_.empty() || cargoId_.empty() || units_ <= 0 || day_ < 0) {
        throw InvalidShipmentException("Warehouse operation has an invalid identifier or value");
    }
}

bool WarehouseOperation::IsInbound() const { return kind_ == WarehouseOperationKind::Inbound; }

bool WarehouseOperation::IsOutbound() const { return kind_ == WarehouseOperationKind::Outbound; }

std::string WarehouseOperation::Describe() const {
    return id_ + " at " + warehouseId_ + ", cargo " + cargoId_ + ", units " + std::to_string(units_);
}

}  // namespace logistics
