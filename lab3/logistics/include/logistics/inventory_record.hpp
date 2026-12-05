#pragma once

#include <string>
#include <vector>

#include "logistics/constants.hpp"

/**
 * @file inventory_record.hpp
 * @brief InventoryRecord declaration.
 */

namespace logistics {

/**
 * @class InventoryRecord
 * @brief Cargo stored in a warehouse zone since a given day.
 */
class InventoryRecord {
    public:
    /**
     * @brief Creates an inventory record.
     * @throws InvalidCargoException for empty identifiers or invalid quantity/day.
     */
    InventoryRecord(std::string cargoId, std::string warehouseId, std::string zoneId, int storedDay,
                    int quantity);

    /// @brief Returns the cargo identifier.
    const std::string& CargoId() const { return cargoId_; }

    /// @brief Returns the warehouse identifier.
    const std::string& WarehouseId() const { return warehouseId_; }

    /// @brief Returns the zone identifier.
    const std::string& ZoneId() const { return zoneId_; }

    /// @brief Returns the storage day.
    int StoredDay() const { return storedDay_; }

    /// @brief Returns the stored quantity.
    int Quantity() const { return quantity_; }

    /**
     * @brief Days spent in storage.
     * @param currentDay current calendar day.
     */
    int AgeDays(int currentDay) const;

    /**
     * @brief Checks whether storage exceeds a limit.
     * @param currentDay current calendar day.
     * @param maxDays maximum storage duration.
     */
    bool IsOverdue(int currentDay, int maxDays) const;

    /// @brief Builds a one-line inventory description.
    std::string Describe() const;

    private:
    std::string cargoId_;
    std::string warehouseId_;
    std::string zoneId_;
    int storedDay_;
    int quantity_;
};

}  // namespace logistics
