#include "logistics/fuel_record.hpp"

#include <algorithm>
#include <cmath>
#include <utility>

#include "logistics/fuel_record.hpp"
#include "logistics/driving_license.hpp"
#include "logistics/maintenance_record.hpp"
#include "logistics/vehicle.hpp"
#include "logistics/truck.hpp"
#include "logistics/van.hpp"
#include "logistics/refrigerated_truck.hpp"
#include "logistics/trailer.hpp"
#include "logistics/vehicle_fleet.hpp"
#include "logistics/exceptions.hpp"

namespace logistics {

namespace {

constexpr double kHundredKilometres = 100.0;

}  // namespace

FuelRecord::FuelRecord(std::string vehicleId, double liters, double pricePerLiter,
                       double odometerKm, int day)
    : vehicleId_(std::move(vehicleId)),
      liters_(liters),
      pricePerLiter_(pricePerLiter),
      odometerKm_(odometerKm),
      day_(day) {
    const bool valuesValid = liters_ > 0.0 && pricePerLiter_ > 0.0 && odometerKm_ >= 0.0;
    if (vehicleId_.empty() || !valuesValid || day_ < 0) {
        throw InvalidVehicleException("Fuel record has an invalid vehicle or value");
    }
}

double FuelRecord::Cost() const { return liters_ * pricePerLiter_; }

double FuelRecord::ConsumptionPer100Km(double previousOdometerKm) const {
    const double distanceKm = odometerKm_ - previousOdometerKm;
    if (distanceKm <= 0.0) {
        throw InvalidVehicleException("Fuel distance must be positive");
    }
    return (liters_ / distanceKm) * kHundredKilometres;
}

}  // namespace logistics
