#pragma once

#include <memory>
#include <string>
#include <vector>

#include "logistics/constants.hpp"

#include "logistics/truck.hpp"

/**
 * @file refrigerated_truck.hpp
 * @brief RefrigeratedTruck declaration.
 */

namespace logistics {

/**
 * @class RefrigeratedTruck
 * @brief Truck with a controlled temperature compartment.
 */
class RefrigeratedTruck : public Truck {
    public:
    /**
     * @brief Creates a refrigerated truck.
     * @throws InvalidVehicleException for an inverted temperature range.
     */
    RefrigeratedTruck(std::string id, std::string plateNumber, double capacityKg,
                      double capacityVolumeM3, double odometerKm, double fuelLiters, int axleCount,
                      double maxTrailerWeightKg, double minTemperatureC, double maxTemperatureC);

    /// @brief Returns the minimum compartment temperature.
    double MinTemperatureC() const { return minTemperatureC_; }

    /// @brief Returns the maximum compartment temperature.
    double MaxTemperatureC() const { return maxTemperatureC_; }

    /**
     * @brief Checks whether the compartment can hold a required temperature.
     * @param requiredTemperatureC target temperature.
     */
    bool KeepsTemperature(double requiredTemperatureC) const;

    /// @brief Returns the vehicle type name.
    std::string TypeName() const override { return "refrigerated truck"; }

    /// @brief Returns fuel consumption per 100 km.
    double FuelPer100Km() const override { return kRefrigeratedFuelPer100Km; }

    private:
    double minTemperatureC_;
    double maxTemperatureC_;
};

}  // namespace logistics
