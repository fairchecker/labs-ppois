#pragma once

#include <string>
#include <vector>

#include "logistics/constants.hpp"

#include "logistics/address.hpp"
#include "logistics/cargo.hpp"

/**
 * @file warehouse.hpp
 * @brief Warehouse declaration.
 */

namespace logistics {

/**
 * @class Warehouse
 * @brief Storage facility with weight and volume capacity.
 */
class Warehouse {
    public:
    /**
     * @brief Creates a warehouse.
     * @throws InvalidCargoException for empty identifiers or invalid capacities.
     */
    Warehouse(std::string id, std::string name, Address address, double capacityKg,
              double capacityM3);

    /// @brief Returns the warehouse identifier.
    const std::string& Id() const { return id_; }

    /// @brief Returns the warehouse name.
    const std::string& Name() const { return name_; }

    /// @brief Returns the warehouse address.
    const Address& Location() const { return address_; }

    /// @brief Returns the weight capacity.
    double CapacityKg() const { return capacityKg_; }

    /// @brief Returns the used weight capacity.
    double UsedKg() const { return usedKg_; }

    /// @brief Returns the volume capacity.
    double CapacityM3() const { return capacityM3_; }

    /// @brief Returns the used volume capacity.
    double UsedM3() const { return usedM3_; }

    /**
     * @brief Checks whether a load fits the remaining capacity.
     * @param weightKg load weight.
     * @param volumeM3 load volume.
     */
    bool CanStore(double weightKg, double volumeM3) const;

    /**
     * @brief Stores cargo in the warehouse.
     * @throws WarehouseCapacityException when the load does not fit.
     */
    void Store(const Cargo& cargo);

    /**
     * @brief Releases capacity from the warehouse.
     * @throws WarehouseCapacityException when more is released than stored.
     */
    void Release(double weightKg, double volumeM3);

    /// @brief Returns the higher of weight and volume utilization.
    double UtilizationPercent() const;

    /// @brief Checks whether any capacity is exhausted.
    bool IsFull() const;

    /// @brief Builds a one-line warehouse summary.
    std::string Describe() const;

    private:
    std::string id_;
    std::string name_;
    Address address_;
    double capacityKg_;
    double usedKg_;
    double capacityM3_;
    double usedM3_;
};

}  // namespace logistics
