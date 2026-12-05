#include "logistics/truck.hpp"

#include <algorithm>
#include <cmath>
#include <utility>

#include "logistics/truck.hpp"
#include "logistics/driving_license.hpp"
#include "logistics/maintenance_record.hpp"
#include "logistics/fuel_record.hpp"
#include "logistics/vehicle.hpp"
#include "logistics/van.hpp"
#include "logistics/refrigerated_truck.hpp"
#include "logistics/trailer.hpp"
#include "logistics/vehicle_fleet.hpp"
#include "logistics/exceptions.hpp"

namespace logistics {

namespace {

constexpr int kMaxAxles = 12;

}  // namespace

Truck::Truck(std::string id, std::string plateNumber, double capacityKg, double capacityVolumeM3,
             double odometerKm, double fuelLiters, int axleCount, double maxTrailerWeightKg)
    : Vehicle(std::move(id), std::move(plateNumber), capacityKg, capacityVolumeM3, odometerKm,
              fuelLiters),
      axleCount_(axleCount),
      maxTrailerWeightKg_(maxTrailerWeightKg) {
    if (axleCount_ < 2 || axleCount_ > kMaxAxles || maxTrailerWeightKg_ < 0.0) {
        throw InvalidVehicleException("Truck requires a valid axle count and trailer limit");
    }
}

bool Truck::CanPull(double trailerWeightKg) const {
    return trailerWeightKg > 0.0 && trailerWeightKg <= maxTrailerWeightKg_;
}

}  // namespace logistics
