#pragma once

#include <memory>
#include <string>
#include <vector>

#include "logistics/constants.hpp"

/**
 * @file delivery_slot.hpp
 * @brief DeliverySlot declaration.
 */

namespace logistics {

/**
 * @class DeliverySlot
 * @brief Time window promised to the client.
 */
class DeliverySlot {
    public:
    /**
     * @brief Creates a delivery slot.
     * @throws InvalidOrderException when the day or hour window is invalid.
     */
    DeliverySlot(std::string id, std::string orderId, int day, int startHour, int endHour);

    /// @brief Returns the slot identifier.
    const std::string& Id() const { return id_; }

    /// @brief Returns the order identifier.
    const std::string& OrderId() const { return orderId_; }

    /// @brief Returns the delivery day.
    int Day() const { return day_; }

    /// @brief Returns the inclusive start hour.
    int StartHour() const { return startHour_; }

    /// @brief Returns the exclusive end hour.
    int EndHour() const { return endHour_; }

    /// @brief Returns the window length in hours.
    int DurationHours() const;

    /**
     * @brief Checks whether two slots overlap.
     * @param other slot on the same or another day.
     */
    bool Overlaps(const DeliverySlot& other) const;

    /**
     * @brief Checks whether an hour falls inside the slot.
     * @param day delivery day.
     * @param hour hour of the day.
     */
    bool ContainsHour(int day, int hour) const;

    private:
    std::string id_;
    std::string orderId_;
    int day_;
    int startHour_;
    int endHour_;
};

}  // namespace logistics
