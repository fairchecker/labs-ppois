#pragma once

#include <string>
#include <vector>

#include "logistics/constants.hpp"

#include "logistics/cargo.hpp"

/**
 * @file oversized_cargo.hpp
 * @brief OversizedCargo declaration.
 */

namespace logistics {

/**
 * @class OversizedCargo
 * @brief Cargo whose dimensions require route permits.
 */
class OversizedCargo : public Cargo {
    public:
    /**
     * @brief Creates oversized cargo.
     * @throws InvalidCargoException when a dimension is not positive.
     */
    OversizedCargo(std::string id, std::string description, double weightKg, double volumeM3,
                   double declaredValue, std::string ownerId, double lengthCm, double widthCm,
                   double heightCm);

    /// @brief Returns the length in centimetres.
    double LengthCm() const { return lengthCm_; }

    /// @brief Returns the width in centimetres.
    double WidthCm() const { return widthCm_; }

    /// @brief Returns the height in centimetres.
    double HeightCm() const { return heightCm_; }

    /// @brief Returns the longest side in centimetres.
    double LongestSideCm() const;

    /// @brief Checks whether a special transport permit is required.
    bool NeedsPermit() const;

    /// @brief Returns the cargo category.
    std::string Category() const override { return "oversized"; }

    private:
    double lengthCm_;
    double widthCm_;
    double heightCm_;
};

}  // namespace logistics
