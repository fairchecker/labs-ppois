#pragma once

#include <string>
#include <vector>

#include "logistics/constants.hpp"

#include "logistics/cargo.hpp"

/**
 * @file perishable_cargo.hpp
 * @brief PerishableCargo declaration.
 */

namespace logistics {

/**
 * @class PerishableCargo
 * @brief Cargo with a temperature range and limited shelf life.
 */
class PerishableCargo : public Cargo {
    public:
    /**
     * @brief Creates perishable cargo.
     * @throws InvalidCargoException for an inverted temperature range or non-positive shelf life.
     */
    PerishableCargo(std::string id, std::string description, double weightKg, double volumeM3,
                    double declaredValue, std::string ownerId, double minTemperatureC,
                    double maxTemperatureC, int shelfLifeHours);

    /// @brief Returns the minimum allowed temperature.
    double MinTemperatureC() const { return minTemperatureC_; }

    /// @brief Returns the maximum allowed temperature.
    double MaxTemperatureC() const { return maxTemperatureC_; }

    /// @brief Returns the shelf life in hours.
    int ShelfLifeHours() const { return shelfLifeHours_; }

    /**
     * @brief Checks whether a vehicle temperature keeps the cargo fresh.
     * @param temperatureC transport temperature.
     */
    bool IsTemperatureCompatible(double temperatureC) const;

    /**
     * @brief Checks whether the shelf life has been exhausted.
     * @param hoursInTransit elapsed hours.
     */
    bool IsExpired(int hoursInTransit) const;

    /**
     * @brief Remaining shelf life after elapsed hours.
     * @param elapsedHours hours already spent in transit.
     */
    int RemainingShelfLifeHours(int elapsedHours) const;

    /// @brief Returns the cargo category.
    std::string Category() const override { return "perishable"; }

    private:
    double minTemperatureC_;
    double maxTemperatureC_;
    int shelfLifeHours_;
};

}  // namespace logistics
