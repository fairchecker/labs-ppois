#pragma once

#include <string>
#include <vector>

#include "logistics/constants.hpp"

#include "logistics/cargo.hpp"

/**
 * @file fragile_cargo.hpp
 * @brief FragileCargo declaration.
 */

namespace logistics {

/**
 * @class FragileCargo
 * @brief Cargo that requires shock protection and careful handling.
 */
class FragileCargo : public Cargo {
    public:
    /**
     * @brief Creates fragile cargo.
     * @throws InvalidCargoException when the drop height or packing grade is invalid.
     */
    FragileCargo(std::string id, std::string description, double weightKg, double volumeM3,
                 double declaredValue, std::string ownerId, double maxDropHeightCm, int packingGrade);

    /// @brief Returns the allowed drop height in centimetres.
    double MaxDropHeightCm() const { return maxDropHeightCm_; }

    /// @brief Returns the packing grade in [1, kMaxPackingGrade].
    int PackingGrade() const { return packingGrade_; }

    /// @brief Checks whether the packaging meets kSecurePackingGrade.
    bool IsSecurelyPacked() const;

    /// @brief Returns handling instructions for the loading crew.
    std::string HandlingInstructions() const;

    /// @brief Returns the cargo category.
    std::string Category() const override { return "fragile"; }

    private:
    double maxDropHeightCm_;
    int packingGrade_;
};

}  // namespace logistics
