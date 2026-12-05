#include "logistics/vehicle_fleet.hpp"

#include <algorithm>
#include <cmath>
#include <utility>

#include "logistics/vehicle_fleet.hpp"
#include "logistics/driving_license.hpp"
#include "logistics/maintenance_record.hpp"
#include "logistics/fuel_record.hpp"
#include "logistics/vehicle.hpp"
#include "logistics/truck.hpp"
#include "logistics/van.hpp"
#include "logistics/refrigerated_truck.hpp"
#include "logistics/trailer.hpp"
#include "logistics/exceptions.hpp"

namespace logistics {

void VehicleFleet::AddVehicle(std::unique_ptr<Vehicle> vehicle) {
    if (!vehicle) {
        throw InvalidVehicleException("Cannot register an empty vehicle");
    }
    if (FindVehicle(vehicle->Id()) != nullptr) {
        throw InvalidVehicleException("Vehicle identifier is already registered");
    }
    vehicles_.push_back(std::move(vehicle));
}

Vehicle* VehicleFleet::FindVehicle(const std::string& vehicleId) {
    for (const std::unique_ptr<Vehicle>& vehicle : vehicles_) {
        if (vehicle->Id() == vehicleId) {
            return vehicle.get();
        }
    }
    return nullptr;
}

const Vehicle* VehicleFleet::FindVehicle(const std::string& vehicleId) const {
    for (const std::unique_ptr<Vehicle>& vehicle : vehicles_) {
        if (vehicle->Id() == vehicleId) {
            return vehicle.get();
        }
    }
    return nullptr;
}

std::vector<Vehicle*> VehicleFleet::AvailableVehicles() {
    std::vector<Vehicle*> available;
    for (const std::unique_ptr<Vehicle>& vehicle : vehicles_) {
        if (vehicle->IsAvailable()) {
            available.push_back(vehicle.get());
        }
    }
    return available;
}

bool VehicleFleet::RemoveVehicle(const std::string& vehicleId) {
    const auto found = std::find_if(
        vehicles_.begin(), vehicles_.end(),
        [&vehicleId](const std::unique_ptr<Vehicle>& vehicle) { return vehicle->Id() == vehicleId; });
    if (found == vehicles_.end()) {
        return false;
    }
    vehicles_.erase(found);
    return true;
}

double VehicleFleet::TotalCapacityKg() const {
    double total = 0.0;
    for (const std::unique_ptr<Vehicle>& vehicle : vehicles_) {
        total += vehicle->CapacityKg();
    }
    return total;
}

double VehicleFleet::AvailabilityPercent() const {
    if (vehicles_.empty()) {
        return 0.0;
    }
    std::size_t available = 0;
    for (const std::unique_ptr<Vehicle>& vehicle : vehicles_) {
        if (vehicle->IsAvailable()) {
            ++available;
        }
    }
    const double ratio = static_cast<double>(available) / static_cast<double>(vehicles_.size());
    return ratio * kPercentScale;
}

void VehicleFleet::ScheduleMaintenance(const MaintenanceRecord& record) {
    Vehicle* vehicle = FindVehicle(record.VehicleId());
    if (vehicle == nullptr) {
        throw InvalidVehicleException("Maintenance record refers to an unknown vehicle");
    }
    vehicle->SendToMaintenance();
    maintenanceRecords_.push_back(record);
}

void VehicleFleet::RecordFuel(const FuelRecord& record) {
    if (FindVehicle(record.VehicleId()) == nullptr) {
        throw InvalidVehicleException("Fuel record refers to an unknown vehicle");
    }
    fuelRecords_.push_back(record);
}

}  // namespace logistics
