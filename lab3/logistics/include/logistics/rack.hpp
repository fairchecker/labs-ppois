#pragma once

#include <string>
#include <vector>

#include "logistics/constants.hpp"

/**
 * @file rack.hpp
 * @brief Rack declaration.
 */

namespace logistics {

/**
 * @class Rack
 * @brief Storage rack inside a zone.
 */
class Rack {
    public:
    /**
     * @brief Creates a rack.
     * @throws WarehouseCapacityException for an empty identifier or invalid capacity.
     */
    Rack(std::string id, std::string zoneId, int capacitySlots);

    /// @brief Returns the rack identifier.
    const std::string& Id() const { return id_; }

    /// @brief Returns the zone identifier.
    const std::string& ZoneId() const { return zoneId_; }

    /// @brief Returns the slot capacity.
    int CapacitySlots() const { return capacitySlots_; }

    /// @brief Returns the occupied slots.
    int OccupiedSlots() const { return occupiedSlots_; }

    /**
     * @brief Occupies one slot.
     * @throws WarehouseCapacityException when the rack is full.
     */
    void PlaceSlot();

    /**
     * @brief Releases one slot.
     * @throws WarehouseCapacityException when the rack is empty.
     */
    void RemoveSlot();

    /// @brief Checks whether the rack is full.
    bool IsFull() const;

    private:
    std::string id_;
    std::string zoneId_;
    int capacitySlots_;
    int occupiedSlots_;
};

}  // namespace logistics
