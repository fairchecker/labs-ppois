#include "logistics/storage_zone.hpp"

#include <algorithm>
#include <utility>

#include "logistics/storage_zone.hpp"
#include "logistics/warehouse.hpp"
#include "logistics/rack.hpp"
#include "logistics/inventory_record.hpp"
#include "logistics/warehouse_operation.hpp"
#include "logistics/exceptions.hpp"

namespace logistics {

StorageZone::StorageZone(std::string id, std::string name, double targetTemperatureC,
                         int capacitySlots)
    : id_(std::move(id)),
      name_(std::move(name)),
      targetTemperatureC_(targetTemperatureC),
      capacitySlots_(capacitySlots),
      occupiedSlots_(0) {
    if (id_.empty() || name_.empty() || capacitySlots_ <= 0) {
        throw InvalidCargoException("Storage zone requires an identifier, name and positive capacity");
    }
}

bool StorageZone::Fits(int slots) const {
    return slots >= 0 && occupiedSlots_ + slots <= capacitySlots_;
}

void StorageZone::Occupy(int slots) {
    if (slots <= 0 || !Fits(slots)) {
        throw WarehouseCapacityException("Storage zone does not have enough free slots");
    }
    occupiedSlots_ += slots;
}

void StorageZone::Release(int slots) {
    if (slots <= 0 || slots > occupiedSlots_) {
        throw WarehouseCapacityException("Released slots exceed the occupied slots");
    }
    occupiedSlots_ -= slots;
}

bool StorageZone::IsTemperatureSuitable(const PerishableCargo& cargo) const {
    return cargo.IsTemperatureCompatible(targetTemperatureC_);
}

double StorageZone::UtilizationPercent() const {
    const double ratio = static_cast<double>(occupiedSlots_) / static_cast<double>(capacitySlots_);
    return ratio * kWarehousePercentScale;
}

}  // namespace logistics
