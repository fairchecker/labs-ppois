#pragma once

#include <string>
#include <vector>

#include "logistics/constants.hpp"

#include "logistics/cargo.hpp"

/**
 * @file cargo_manifest.hpp
 * @brief CargoManifest declaration.
 */

namespace logistics {

/**
 * @class CargoManifest
 * @brief Accumulates cargo identifiers and their aggregate metrics.
 */
class CargoManifest {
    public:
    /**
     * @brief Creates an empty manifest.
     * @param maxWeightKg positive weight limit.
     * @throws InvalidCargoException when the limit is not positive.
     */
    explicit CargoManifest(double maxWeightKg = kDefaultManifestWeightKg);

    /// @brief Returns the manifest weight limit.
    double MaxWeightKg() const { return maxWeightKg_; }

    /// @brief Returns the cargo identifiers in insertion order.
    const std::vector<std::string>& CargoIds() const { return cargoIds_; }

    /// @brief Returns the total weight of all added cargo.
    double TotalWeightKg() const { return totalWeightKg_; }

    /// @brief Returns the total declared value.
    double TotalValue() const { return totalValue_; }

    /**
     * @brief Adds cargo to the manifest.
     * @throws InvalidCargoException when the same cargo is added twice.
     */
    void AddCargo(const Cargo& cargo);

    /**
     * @brief Removes cargo from the manifest by identifier.
     * @param cargo cargo to remove.
     * @return true when the cargo was present.
     */
    bool RemoveCargo(const Cargo& cargo);

    /// @brief Checks whether the manifest is empty.
    bool IsEmpty() const { return cargoIds_.empty(); }

    /// @brief Average declared value per kilogram, zero for an empty manifest.
    double AverageValuePerKg() const;

    /// @brief Returns the number of cargo units.
    std::size_t Size() const { return cargoIds_.size(); }

    private:
    std::vector<std::string> cargoIds_;
    double totalWeightKg_ = 0.0;
    double totalValue_ = 0.0;
    double maxWeightKg_ = kDefaultManifestWeightKg;
};

}  // namespace logistics
