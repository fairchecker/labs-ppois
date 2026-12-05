#pragma once

#include <memory>
#include <string>
#include <vector>

#include "logistics/constants.hpp"

#include "logistics/address.hpp"
#include "logistics/order.hpp"

/**
 * @file bulk_order.hpp
 * @brief BulkOrder declaration.
 */

namespace logistics {

/**
 * @class BulkOrder
 * @brief Heavy order that may need a crane and extra loading time.
 */
class BulkOrder : public Order {
    public:
    /**
     * @brief Creates a bulk order.
     * @throws InvalidOrderException when loading hours are not positive.
     */
    BulkOrder(std::string id, std::string clientId, std::string cargoId, Address origin,
              Address destination, int createdDay, double price, bool requiresCrane,
              double loadingHours);

    /// @brief Checks whether a crane is required.
    bool RequiresCrane() const { return requiresCrane_; }

    /// @brief Returns the planned loading time in hours.
    double LoadingHours() const { return loadingHours_; }

    /**
     * @brief Loading cost at an hourly rate.
     * @param hourlyRate cost of one loading hour.
     */
    double LoadingCost(double hourlyRate) const;

    /**
     * @brief Total handling cost with an optional crane fee.
     * @param hourlyRate cost of one loading hour.
     * @param craneFee fixed crane fee.
     */
    double TotalHandlingCost(double hourlyRate, double craneFee) const;

    /// @brief Returns the order type name.
    std::string TypeName() const override { return "bulk"; }

    private:
    bool requiresCrane_;
    double loadingHours_;
};

}  // namespace logistics
