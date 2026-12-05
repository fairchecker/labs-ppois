#include "logistics/inventory_record.hpp"

#include <algorithm>
#include <utility>

#include "logistics/inventory_record.hpp"
#include "logistics/warehouse.hpp"
#include "logistics/storage_zone.hpp"
#include "logistics/rack.hpp"
#include "logistics/warehouse_operation.hpp"
#include "logistics/exceptions.hpp"

namespace logistics {

InventoryRecord::InventoryRecord(std::string cargoId, std::string warehouseId, std::string zoneId,
                                 int storedDay, int quantity)
    : cargoId_(std::move(cargoId)),
      warehouseId_(std::move(warehouseId)),
      zoneId_(std::move(zoneId)),
      storedDay_(storedDay),
      quantity_(quantity) {
    if (cargoId_.empty() || warehouseId_.empty() || zoneId_.empty() || storedDay_ < 0 ||
        quantity_ <= 0) {
        throw InvalidCargoException("Inventory record has an invalid identifier, day or quantity");
    }
}

int InventoryRecord::AgeDays(int currentDay) const { return std::max(0, currentDay - storedDay_); }

bool InventoryRecord::IsOverdue(int currentDay, int maxDays) const {
    if (maxDays < 0) {
        throw InvalidCargoException("Maximum storage duration cannot be negative");
    }
    return AgeDays(currentDay) > maxDays;
}

std::string InventoryRecord::Describe() const {
    return cargoId_ + " in " + warehouseId_ + "/" + zoneId_ + ", quantity " +
           std::to_string(quantity_);
}

}  // namespace logistics
