#pragma once

#include <memory>
#include <string>
#include <vector>

#include "logistics/constants.hpp"

/**
 * @file fuel_record.hpp
 * @brief FuelRecord declaration.
 */

namespace logistics {

/**
 * @class FuelRecord
 * @brief Refuelling event with volume, price and odometer reading.
 */
class FuelRecord {
    public:
    /**
     * @brief Creates a fuel record.
     * @throws InvalidVehicleException when the vehicle is empty or a value is not positive.
     */
    FuelRecord(std::string vehicleId, double liters, double pricePerLiter, double odometerKm,
               int day);

    /// @brief Returns the vehicle identifier.
    const std::string& VehicleId() const { return vehicleId_; }

    /// @brief Returns the refuelled volume.
    double Liters() const { return liters_; }

    /// @brief Returns the price per litre.
    double PricePerLiter() const { return pricePerLiter_; }

    /// @brief Returns the odometer reading.
    double OdometerKm() const { return odometerKm_; }

    /// @brief Returns the refuelling day.
    int Day() const { return day_; }

    /// @brief Returns the total refuelling cost.
    double Cost() const;

    /**
     * @brief Fuel consumption since a previous reading.
     * @param previousOdometerKm odometer before this refuelling.
     * @throws InvalidVehicleException when the distance is not positive.
     */
    double ConsumptionPer100Km(double previousOdometerKm) const;

    private:
    std::string vehicleId_;
    double liters_;
    double pricePerLiter_;
    double odometerKm_;
    int day_;
};

}  // namespace logistics
