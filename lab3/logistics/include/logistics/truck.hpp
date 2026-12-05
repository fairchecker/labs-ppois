#pragma once

#include <memory>
#include <string>
#include <vector>

#include "logistics/constants.hpp"

#include "logistics/vehicle.hpp"

/**
 * @file truck.hpp
 * @brief Truck declaration.
 */

namespace logistics {

/**
 * @class Truck
 * @brief Heavy vehicle that can pull a trailer.
 */
class Truck : public Vehicle {
    public:
    /**
     * @brief Creates a truck.
     * @throws InvalidVehicleException for invalid axle or trailer limits.
     */
    Truck(std::string id, std::string plateNumber, double capacityKg, double capacityVolumeM3,
          double odometerKm, double fuelLiters, int axleCount, double maxTrailerWeightKg);

    /// @brief Returns the axle count.
    int AxleCount() const { return axleCount_; }

    /// @brief Returns the maximum trailer weight.
    double MaxTrailerWeightKg() const { return maxTrailerWeightKg_; }

    /**
     * @brief Checks whether the truck can pull a trailer.
     * @param trailerWeightKg loaded trailer weight.
     */
    bool CanPull(double trailerWeightKg) const;

    /// @brief Returns the vehicle type name.
    std::string TypeName() const override { return "truck"; }

    /// @brief Returns fuel consumption per 100 km.
    double FuelPer100Km() const override { return kTruckFuelPer100Km; }

    private:
    int axleCount_;
    double maxTrailerWeightKg_;
};

}  // namespace logistics
