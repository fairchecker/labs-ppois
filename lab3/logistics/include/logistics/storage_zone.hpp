#pragma once

#include <string>
#include <vector>

#include "logistics/constants.hpp"

#include "logistics/perishable_cargo.hpp"

/**
 * @file storage_zone.hpp
 * @brief StorageZone declaration.
 */

namespace logistics {

/**
 * @class StorageZone
 * @brief Temperature-controlled area with a slot count.
 */
class StorageZone {
    public:
    /**
     * @brief Creates a storage zone.
     * @throws InvalidCargoException for empty identifiers or invalid capacity.
     */
    StorageZone(std::string id, std::string name, double targetTemperatureC, int capacitySlots);

    /// @brief Returns the zone identifier.
    const std::string& Id() const { return id_; }

    /// @brief Returns the zone name.
    const std::string& Name() const { return name_; }

    /// @brief Returns the target temperature.
    double TargetTemperatureC() const { return targetTemperatureC_; }

    /// @brief Returns the slot capacity.
    int CapacitySlots() const { return capacitySlots_; }

    /// @brief Returns the occupied slots.
    int OccupiedSlots() const { return occupiedSlots_; }

    /**
     * @brief Checks whether a number of slots fits.
     * @param slots requested slots.
     */
    bool Fits(int slots) const;

    /**
     * @brief Occupies slots.
     * @throws WarehouseCapacityException when there are not enough free slots.
     */
    void Occupy(int slots);

    /**
     * @brief Releases occupied slots.
     * @throws WarehouseCapacityException when more slots are released than occupied.
     */
    void Release(int slots);

    /**
     * @brief Checks whether the zone temperature suits perishable cargo.
     * @param cargo perishable cargo.
     */
    bool IsTemperatureSuitable(const PerishableCargo& cargo) const;

    /// @brief Returns slot utilization as a percentage.
    double UtilizationPercent() const;

    private:
    std::string id_;
    std::string name_;
    double targetTemperatureC_;
    int capacitySlots_;
    int occupiedSlots_;
};

}  // namespace logistics
