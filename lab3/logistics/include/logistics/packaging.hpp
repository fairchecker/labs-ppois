#pragma once

#include <string>
#include <vector>

#include "logistics/constants.hpp"

/**
 * @file packaging.hpp
 * @brief Packaging declaration.
 */

namespace logistics {

/// @brief Packaging materials supported by the warehouse.
enum class PackagingType { Box, Crate, Pallet, Bag };

/**
 * @class Packaging
 * @brief Reusable or disposable packaging batch.
 */
class Packaging {
    public:
    /**
     * @brief Creates a packaging batch.
     * @throws InvalidCargoException for a negative unit cost or count.
     */
    Packaging(PackagingType type, double costPerUnit, int units);

    /// @brief Returns the packaging type.
    PackagingType Type() const { return type_; }

    /// @brief Returns the cost of one unit.
    double CostPerUnit() const { return costPerUnit_; }

    /// @brief Returns the number of units.
    int Units() const { return units_; }

    /// @brief Returns the total packaging cost.
    double TotalCost() const;

    /**
     * @brief Adds units to the batch.
     * @param units positive number of units.
     * @throws InvalidCargoException when units is not positive.
     */
    void AddUnits(int units);

    /// @brief Checks whether the material can be returned for reuse.
    bool IsReusable() const;

    /// @brief Returns the packaging type name.
    std::string TypeName() const;

    private:
    PackagingType type_;
    double costPerUnit_;
    int units_;
};

}  // namespace logistics
