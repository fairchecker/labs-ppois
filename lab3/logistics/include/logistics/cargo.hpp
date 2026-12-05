#pragma once

#include <string>
#include <vector>

#include "logistics/constants.hpp"

/**
 * @file cargo.hpp
 * @brief Cargo declaration.
 */

namespace logistics {

/**
 * @class Cargo
 * @brief Base shipment unit with weight, volume and declared value.
 */
class Cargo {
    public:
    /**
     * @brief Creates a cargo record.
     * @throws InvalidCargoException when an identifier is empty or a measure is invalid.
     */
    Cargo(std::string id, std::string description, double weightKg, double volumeM3,
          double declaredValue, std::string ownerId);

    /// @brief Virtual destructor for polymorphic cargo collections.
    virtual ~Cargo() = default;

    /// @brief Returns the cargo identifier.
    const std::string& Id() const { return id_; }

    /// @brief Returns the cargo description.
    const std::string& Description() const { return description_; }

    /// @brief Returns the weight in kilograms.
    double WeightKg() const { return weightKg_; }

    /// @brief Returns the volume in cubic metres.
    double VolumeM3() const { return volumeM3_; }

    /// @brief Returns the declared value in currency units.
    double DeclaredValue() const { return declaredValue_; }

    /// @brief Returns the owning client identifier.
    const std::string& OwnerId() const { return ownerId_; }

    /**
     * @brief Volumetric density.
     * @return kilograms per cubic metre.
     */
    double DensityKgPerM3() const;

    /**
     * @brief Checks whether the cargo is heavier than a limit.
     * @param limitKg positive weight limit.
     */
    bool IsOverweight(double limitKg) const;

    /**
     * @brief Declared value per kilogram.
     * @return value in currency units per kilogram.
     */
    double ValuePerKg() const;

    /**
     * @brief Builds a one-line cargo summary.
     * @return "category: description, W kg".
     */
    std::string Describe() const;

    /// @brief Returns the cargo category implemented by the hierarchy.
    virtual std::string Category() const { return "general"; }

    protected:
    std::string id_;
    std::string description_;
    double weightKg_;
    double volumeM3_;
    double declaredValue_;
    std::string ownerId_;
};

}  // namespace logistics
