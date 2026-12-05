#pragma once

#include <memory>
#include <string>
#include <vector>

#include "logistics/constants.hpp"

#include "logistics/address.hpp"
#include "logistics/order.hpp"

/**
 * @file express_order.hpp
 * @brief ExpressOrder declaration.
 */

namespace logistics {

/**
 * @class ExpressOrder
 * @brief Order with a guaranteed deadline and a price surcharge.
 */
class ExpressOrder : public Order {
    public:
    /**
     * @brief Creates an express order.
     * @throws InvalidOrderException when the deadline precedes creation or the surcharge is invalid.
     */
    ExpressOrder(std::string id, std::string clientId, std::string cargoId, Address origin,
                 Address destination, int createdDay, double price, int deadlineDay,
                 double surchargePercent);

    /// @brief Returns the promised delivery day.
    int DeadlineDay() const { return deadlineDay_; }

    /// @brief Returns the surcharge percentage.
    double SurchargePercent() const { return surchargePercent_; }

    /**
     * @brief Checks whether the deadline has passed while the order is open.
     * @param currentDay current calendar day.
     */
    bool IsLate(int currentDay) const;

    /**
     * @brief Applies the express surcharge to a base price.
     * @param basePrice price before the surcharge.
     */
    double ApplySurcharge(double basePrice) const;

    /// @brief Returns the order type name.
    std::string TypeName() const override { return "express"; }

    private:
    int deadlineDay_;
    double surchargePercent_;
};

}  // namespace logistics
