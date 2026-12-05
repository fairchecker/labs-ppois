#include "logistics/trailer.hpp"

#include <algorithm>
#include <cmath>
#include <utility>

#include "logistics/trailer.hpp"
#include "logistics/driving_license.hpp"
#include "logistics/maintenance_record.hpp"
#include "logistics/fuel_record.hpp"
#include "logistics/vehicle.hpp"
#include "logistics/truck.hpp"
#include "logistics/van.hpp"
#include "logistics/refrigerated_truck.hpp"
#include "logistics/vehicle_fleet.hpp"
#include "logistics/exceptions.hpp"

namespace logistics {

Trailer::Trailer(std::string id, std::string plateNumber, double capacityKg, double volumeM3,
                 bool refrigerated)
    : id_(std::move(id)),
      plateNumber_(std::move(plateNumber)),
      capacityKg_(capacityKg),
      volumeM3_(volumeM3),
      refrigerated_(refrigerated) {
    if (id_.empty() || plateNumber_.empty() || capacityKg_ <= 0.0 || volumeM3_ <= 0.0) {
        throw InvalidVehicleException("Trailer requires an identifier, plate and valid measures");
    }
}

void Trailer::AttachTo(const std::string& vehicleId) {
    if (vehicleId.empty()) {
        throw InvalidVehicleException("Trailer attachment requires a vehicle identifier");
    }
    if (IsAttached()) {
        throw InvalidVehicleException("Trailer is already attached");
    }
    attachedVehicleId_ = vehicleId;
}

void Trailer::Detach() {
    if (!IsAttached()) {
        throw InvalidVehicleException("Trailer is not attached");
    }
    attachedVehicleId_.clear();
}

bool Trailer::CanCarry(double weightKg, double volumeM3) const {
    if (weightKg < 0.0 || volumeM3 < 0.0) {
        return false;
    }
    return weightKg <= capacityKg_ && volumeM3 <= volumeM3_;
}

}  // namespace logistics
