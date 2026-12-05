#include "logistics/refrigerated_truck.hpp"

#include <algorithm>
#include <cmath>
#include <utility>

#include "logistics/refrigerated_truck.hpp"
#include "logistics/driving_license.hpp"
#include "logistics/maintenance_record.hpp"
#include "logistics/fuel_record.hpp"
#include "logistics/vehicle.hpp"
#include "logistics/truck.hpp"
#include "logistics/van.hpp"
#include "logistics/trailer.hpp"
#include "logistics/vehicle_fleet.hpp"
#include "logistics/exceptions.hpp"

namespace logistics {

RefrigeratedTruck::RefrigeratedTruck(std::string id, std::string plateNumber, double capacityKg,
                                     double capacityVolumeM3, double odometerKm, double fuelLiters,
                                     int axleCount, double maxTrailerWeightKg,
                                     double minTemperatureC, double maxTemperatureC)
    : Truck(std::move(id), std::move(plateNumber), capacityKg, capacityVolumeM3, odometerKm,
            fuelLiters, axleCount, maxTrailerWeightKg),
      minTemperatureC_(minTemperatureC),
      maxTemperatureC_(maxTemperatureC) {
    if (minTemperatureC_ >= maxTemperatureC_) {
        throw InvalidVehicleException("Refrigerated truck requires a valid temperature range");
    }
}

bool RefrigeratedTruck::KeepsTemperature(double requiredTemperatureC) const {
    return requiredTemperatureC >= minTemperatureC_ && requiredTemperatureC <= maxTemperatureC_;
}

}  // namespace logistics
