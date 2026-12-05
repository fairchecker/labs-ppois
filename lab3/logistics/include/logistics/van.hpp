#pragma once

#include <memory>
#include <string>
#include <vector>

#include "logistics/constants.hpp"

#include "logistics/vehicle.hpp"

/**
 * @file van.hpp
 * @brief Van declaration.
 */

namespace logistics {

/**
 * @class Van
 * @brief Light vehicle for parcel deliveries.
 */
class Van : public Vehicle {
    public:
    /**
     * @brief Creates a van.
     * @throws InvalidVehicleException when the parcel limit is not positive.
     */
    Van(std::string id, std::string plateNumber, double capacityKg, double capacityVolumeM3,
        double odometerKm, double fuelLiters, bool refrigerated, int maxParcelCount);

    /// @brief Checks whether the van has refrigeration.
    bool IsRefrigerated() const { return refrigerated_; }

    /// @brief Returns the maximum parcel count.
    int MaxParcelCount() const { return maxParcelCount_; }

    /**
     * @brief Checks whether a parcel count fits the van.
     * @param parcelCount parcels to load.
     */
    bool FitsParcels(int parcelCount) const;

    /// @brief Returns the vehicle type name.
    std::string TypeName() const override { return "van"; }

    /// @brief Returns fuel consumption per 100 km.
    double FuelPer100Km() const override { return kVanFuelPer100Km; }

    private:
    bool refrigerated_;
    int maxParcelCount_;
};

}  // namespace logistics
