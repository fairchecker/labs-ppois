#include "logistics/warehouse.hpp"

#include <algorithm>
#include <utility>

#include "logistics/warehouse.hpp"
#include "logistics/storage_zone.hpp"
#include "logistics/rack.hpp"
#include "logistics/inventory_record.hpp"
#include "logistics/warehouse_operation.hpp"
#include "logistics/exceptions.hpp"

namespace logistics {

Warehouse::Warehouse(std::string id, std::string name, Address address, double capacityKg,
                     double capacityM3)
    : id_(std::move(id)),
      name_(std::move(name)),
      address_(std::move(address)),
      capacityKg_(capacityKg),
      usedKg_(0.0),
      capacityM3_(capacityM3),
      usedM3_(0.0) {
    if (id_.empty() || name_.empty() || capacityKg_ <= 0.0 || capacityM3_ <= 0.0) {
        throw InvalidCargoException("Warehouse requires an identifier, name and positive capacities");
    }
}

bool Warehouse::CanStore(double weightKg, double volumeM3) const {
    if (weightKg < 0.0 || volumeM3 < 0.0) {
        return false;
    }
    return usedKg_ + weightKg <= capacityKg_ && usedM3_ + volumeM3 <= capacityM3_;
}

void Warehouse::Store(const Cargo& cargo) {
    if (!CanStore(cargo.WeightKg(), cargo.VolumeM3())) {
        throw WarehouseCapacityException("Warehouse cannot store the cargo");
    }
    usedKg_ += cargo.WeightKg();
    usedM3_ += cargo.VolumeM3();
}

void Warehouse::Release(double weightKg, double volumeM3) {
    if (weightKg < 0.0 || volumeM3 < 0.0 || weightKg > usedKg_ || volumeM3 > usedM3_) {
        throw WarehouseCapacityException("Released capacity exceeds the stored capacity");
    }
    usedKg_ -= weightKg;
    usedM3_ -= volumeM3;
}

double Warehouse::UtilizationPercent() const {
    const double weightRatio = usedKg_ / capacityKg_;
    const double volumeRatio = usedM3_ / capacityM3_;
    return std::max(weightRatio, volumeRatio) * kWarehousePercentScale;
}

bool Warehouse::IsFull() const {
    return usedKg_ >= capacityKg_ || usedM3_ >= capacityM3_;
}

std::string Warehouse::Describe() const {
    return name_ + " (" + id_ + ") at " + address_.City() + ", stored " + std::to_string(usedKg_) +
           " kg";
}

}  // namespace logistics
