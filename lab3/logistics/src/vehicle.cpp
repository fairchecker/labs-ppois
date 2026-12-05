#include "logistics/vehicle.hpp"

#include <algorithm>
#include <cmath>
#include <utility>

#include "logistics/vehicle.hpp"
#include "logistics/driving_license.hpp"
#include "logistics/maintenance_record.hpp"
#include "logistics/fuel_record.hpp"
#include "logistics/truck.hpp"
#include "logistics/van.hpp"
#include "logistics/refrigerated_truck.hpp"
#include "logistics/trailer.hpp"
#include "logistics/vehicle_fleet.hpp"
#include "logistics/exceptions.hpp"

namespace logistics {

namespace {

constexpr double kHundredKilometres = 100.0;

bool IsWorkingStatus(VehicleStatus status) {
    return status == VehicleStatus::Available || status == VehicleStatus::OnRoute;
}

}  // namespace

Vehicle::Vehicle(std::string id, std::string plateNumber, double capacityKg,
                 double capacityVolumeM3, double odometerKm, double fuelLiters)
    : id_(std::move(id)),
      plateNumber_(std::move(plateNumber)),
      capacityKg_(capacityKg),
      capacityVolumeM3_(capacityVolumeM3),
      odometerKm_(odometerKm),
      fuelLiters_(fuelLiters),
      status_(VehicleStatus::Available) {
    const bool measuresValid = capacityKg_ > 0.0 && capacityVolumeM3_ > 0.0;
    if (id_.empty() || plateNumber_.empty() || !measuresValid || odometerKm_ < 0.0 ||
        fuelLiters_ < 0.0) {
        throw InvalidVehicleException("Vehicle requires an identifier, plate and valid measures");
    }
}

bool Vehicle::CanCarry(double weightKg, double volumeM3) const {
    if (weightKg < 0.0 || volumeM3 < 0.0) {
        return false;
    }
    return weightKg <= capacityKg_ && volumeM3 <= capacityVolumeM3_;
}

double Vehicle::UtilizationPercent(double weightKg) const {
    if (weightKg < 0.0) {
        throw InvalidVehicleException("Cargo weight cannot be negative");
    }
    const double ratio = weightKg / capacityKg_;
    return std::min(kPercentScale, ratio * kPercentScale);
}

void Vehicle::ValidateLoad(double weightKg, double volumeM3) const {
    if (weightKg < 0.0 || volumeM3 < 0.0) {
        throw InvalidVehicleException("Cargo measures cannot be negative");
    }
    if (!CanCarry(weightKg, volumeM3)) {
        throw VehicleOverloadException("Cargo exceeds the vehicle capacity");
    }
}

void Vehicle::Refuel(double liters, double tankCapacityLiters) {
    if (liters <= 0.0 || tankCapacityLiters <= 0.0) {
        throw InvalidVehicleException("Refuelling volumes must be positive");
    }
    if (fuelLiters_ + liters > tankCapacityLiters) {
        throw InvalidVehicleException("Refuelling exceeds tank capacity");
    }
    fuelLiters_ += liters;
}

void Vehicle::Drive(double distanceKm) {
    if (distanceKm <= 0.0) {
        throw InvalidVehicleException("Distance must be positive");
    }
    if (!IsWorkingStatus(status_)) {
        throw VehicleNotAvailableException("Vehicle cannot drive in its current state");
    }
    const double requiredFuel = (distanceKm / kHundredKilometres) * FuelPer100Km();
    if (requiredFuel > fuelLiters_) {
        throw InvalidVehicleException("Vehicle has insufficient fuel");
    }
    fuelLiters_ -= requiredFuel;
    odometerKm_ += distanceKm;
}

void Vehicle::SendToMaintenance() {
    if (status_ != VehicleStatus::Available) {
        throw VehicleNotAvailableException("Only an available vehicle can enter maintenance");
    }
    status_ = VehicleStatus::Maintenance;
}

void Vehicle::ReturnToService() {
    if (status_ != VehicleStatus::Maintenance) {
        throw VehicleNotAvailableException("Only a vehicle in maintenance can return to service");
    }
    status_ = VehicleStatus::Available;
}

void Vehicle::MarkOnRoute() {
    if (status_ != VehicleStatus::Available) {
        throw VehicleNotAvailableException("Only an available vehicle can start a route");
    }
    status_ = VehicleStatus::OnRoute;
}

void Vehicle::CompleteRoute() {
    if (status_ != VehicleStatus::OnRoute) {
        throw VehicleNotAvailableException("Only a vehicle on a route can complete it");
    }
    status_ = VehicleStatus::Available;
}

void Vehicle::Retire() {
    if (status_ == VehicleStatus::OnRoute) {
        throw VehicleNotAvailableException("A vehicle on a route cannot be retired");
    }
    status_ = VehicleStatus::Retired;
}

double Vehicle::RangeKm() const { return (fuelLiters_ / FuelPer100Km()) * kHundredKilometres; }

}  // namespace logistics
