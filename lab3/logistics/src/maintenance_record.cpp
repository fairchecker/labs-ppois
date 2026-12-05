#include "logistics/maintenance_record.hpp"

#include <algorithm>
#include <cmath>
#include <utility>

#include "logistics/maintenance_record.hpp"
#include "logistics/driving_license.hpp"
#include "logistics/fuel_record.hpp"
#include "logistics/vehicle.hpp"
#include "logistics/truck.hpp"
#include "logistics/van.hpp"
#include "logistics/refrigerated_truck.hpp"
#include "logistics/trailer.hpp"
#include "logistics/vehicle_fleet.hpp"
#include "logistics/exceptions.hpp"

namespace logistics {

namespace {

constexpr int kMinMaintenanceDay = 0;

}  // namespace

MaintenanceRecord::MaintenanceRecord(std::string id, std::string vehicleId, int day,
                                     std::string kind, double cost, double odometerKm,
                                     std::string notes)
    : id_(std::move(id)),
      vehicleId_(std::move(vehicleId)),
      day_(day),
      kind_(std::move(kind)),
      cost_(cost),
      odometerKm_(odometerKm),
      notes_(std::move(notes)) {
    const bool valuesValid = day_ >= kMinMaintenanceDay && cost_ >= 0.0 && odometerKm_ >= 0.0;
    if (id_.empty() || vehicleId_.empty() || kind_.empty() || !valuesValid) {
        throw InvalidVehicleException("Maintenance record has an invalid identifier, kind or value");
    }
}

bool MaintenanceRecord::IsOverdue(double currentOdometerKm, double intervalKm) const {
    if (intervalKm <= 0.0) {
        throw InvalidVehicleException("Maintenance interval must be positive");
    }
    return currentOdometerKm - odometerKm_ >= intervalKm;
}

double MaintenanceRecord::CostPerKm(double previousOdometerKm) const {
    const double distanceKm = odometerKm_ - previousOdometerKm;
    if (distanceKm <= 0.0) {
        throw InvalidVehicleException("Service distance must be positive");
    }
    return cost_ / distanceKm;
}

std::string MaintenanceRecord::Describe() const {
    return kind_ + " on day " + std::to_string(day_) + ", cost " + std::to_string(cost_);
}

}  // namespace logistics
