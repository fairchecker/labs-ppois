#pragma once

#include <string>
#include <vector>

#include "logistics/constants.hpp"

/**
 * @file tariff.hpp
 * @brief Tariff declaration.
 */

namespace logistics {

/**
 * @class Tariff
 * @brief Price rules for a cargo type.
 */
class Tariff {
    public:
    /**
     * @brief Creates a tariff.
     * @throws InvalidTariffException for an empty identifier/type or negative rates.
     */
    Tariff(std::string id, std::string cargoType, double pricePerKm, double minimumCharge,
           double weightRatePerKg, double volumeRatePerM3);

    /// @brief Returns the tariff identifier.
    const std::string& Id() const { return id_; }

    /// @brief Returns the cargo type served by the tariff.
    const std::string& CargoType() const { return cargoType_; }

    /// @brief Returns the price per kilometre.
    double PricePerKm() const { return pricePerKm_; }

    /// @brief Returns the minimum charge.
    double MinimumCharge() const { return minimumCharge_; }

    /// @brief Returns the price per kilogram.
    double WeightRatePerKg() const { return weightRatePerKg_; }

    /// @brief Returns the price per cubic metre.
    double VolumeRatePerM3() const { return volumeRatePerM3_; }

    /**
     * @brief Calculates a shipment price.
     * @param distanceKm route length.
     * @param weightKg cargo weight.
     * @param volumeM3 cargo volume.
     * @throws InvalidTariffException for non-positive measures.
     */
    double Calculate(double distanceKm, double weightKg, double volumeM3) const;

    /**
     * @brief Returns the kilometre rate with a fuel surcharge.
     * @param percent surcharge percentage.
     * @throws InvalidTariffException when the percentage is negative.
     */
    double WithFuelSurcharge(double percent) const;

    /**
     * @brief Checks whether the tariff applies to a cargo type.
     * @param cargoType cargo type name.
     */
    bool IsApplicable(const std::string& cargoType) const;

    private:
    std::string id_;
    std::string cargoType_;
    double pricePerKm_;
    double minimumCharge_;
    double weightRatePerKg_;
    double volumeRatePerM3_;
};

}  // namespace logistics
