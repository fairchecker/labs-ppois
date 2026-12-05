#pragma once

#include <memory>
#include <string>
#include <vector>

#include "logistics/constants.hpp"

#include "logistics/order.hpp"

/**
 * @file order_registry.hpp
 * @brief OrderRegistry declaration.
 */

namespace logistics {

/**
 * @class OrderRegistry
 * @brief Owns orders and supports lookup and filtering.
 */
class OrderRegistry {
    public:
    /// @brief Creates an empty registry.
    OrderRegistry() = default;

    /// @brief Returns all orders.
    const std::vector<std::unique_ptr<Order>>& Orders() const { return orders_; }

    /**
     * @brief Registers an order.
     * @throws InvalidOrderException when the pointer is null or the identifier is duplicated.
     */
    void Place(std::unique_ptr<Order> order);

    /**
     * @brief Finds an order by identifier.
     * @return pointer to the order, or nullptr.
     */
    Order* Find(const std::string& orderId);

    /**
     * @brief Finds an order and fails when it is missing.
     * @throws OrderNotFoundException when the order does not exist.
     */
    Order& Require(const std::string& orderId);

    /// @brief Returns orders in a given status.
    std::vector<Order*> ByStatus(OrderStatus status);

    /**
     * @brief Removes an order.
     * @return true when the order was present.
     */
    bool Remove(const std::string& orderId);

    /// @brief Returns the number of active orders.
    std::size_t ActiveCount() const;

    /// @brief Returns the sum of prices of all orders.
    double TotalValue() const;

    /// @brief Returns the number of registered orders.
    std::size_t Count() const { return orders_.size(); }

    private:
    std::vector<std::unique_ptr<Order>> orders_;
};

}  // namespace logistics
