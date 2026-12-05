#include "logistics/rack.hpp"

#include <algorithm>
#include <utility>

#include "logistics/rack.hpp"
#include "logistics/warehouse.hpp"
#include "logistics/storage_zone.hpp"
#include "logistics/inventory_record.hpp"
#include "logistics/warehouse_operation.hpp"
#include "logistics/exceptions.hpp"

namespace logistics {

Rack::Rack(std::string id, std::string zoneId, int capacitySlots)
    : id_(std::move(id)),
      zoneId_(std::move(zoneId)),
      capacitySlots_(capacitySlots),
      occupiedSlots_(0) {
    if (id_.empty() || zoneId_.empty() || capacitySlots_ <= 0) {
        throw WarehouseCapacityException("Rack requires an identifier, zone and positive capacity");
    }
}

void Rack::PlaceSlot() {
    if (IsFull()) {
        throw WarehouseCapacityException("Rack is full");
    }
    ++occupiedSlots_;
}

void Rack::RemoveSlot() {
    if (occupiedSlots_ == 0) {
        throw WarehouseCapacityException("Rack is empty");
    }
    --occupiedSlots_;
}

bool Rack::IsFull() const { return occupiedSlots_ >= capacitySlots_; }

}  // namespace logistics
