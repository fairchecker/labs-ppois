#pragma once

#include <string>
#include <vector>

#include "logistics/constants.hpp"

#include "logistics/tariff.hpp"

/**
 * @file pricing_engine.hpp
 * @brief PricingEngine declaration.
 */

namespace logistics {

/**
 * @class PricingEngine
 * @brief Selects tariffs and applies the fuel surcharge.
 */
class PricingEngine {
    public:
    /**
     * @brief Creates an empty pricing engine.
     * @throws InvalidTariffException when the fuel surcharge is negative.
     */
    explicit PricingEngine(double fuelSurchargePercent);

    /// @brief Returns the configured fuel surcharge.
    double FuelSurchargePercent() const { return fuelSurchargePercent_; }

    /// @brief Returns the registered tariffs.
    const std::vector<Tariff>& Tariffs() const { return tariffs_; }

    /**
     * @brief Registers a tariff.
     * @throws InvalidTariffException when the identifier or cargo type is already served.
     */
    void AddTariff(const Tariff& tariff);

    /**
     * @brief Finds the tariff for a cargo type.
     * @throws InvalidTariffException when no tariff applies.
     */
    const Tariff& FindFor(const std::string& cargoType) const;

    /**
     * @brief Quotes a shipment price.
     * @throws InvalidTariffException when no tariff applies.
     */
    double Quote(const std::string& cargoType, double distanceKm, double weightKg,
                 double volumeM3) const;

    /// @brief Average kilometre rate across tariffs.
    double AverageBaseRate() const;

    /// @brief Returns the number of tariffs.
    std::size_t TariffCount() const { return tariffs_.size(); }

    private:
    const Tariff* FindForOrNull(const std::string& cargoType) const;

    std::vector<Tariff> tariffs_;
    double fuelSurchargePercent_;
};

}  // namespace logistics
