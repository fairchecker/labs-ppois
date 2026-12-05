#pragma once

#include <memory>
#include <string>
#include <vector>

#include "logistics/constants.hpp"

#include "logistics/address.hpp"

/**
 * @file order.hpp
 * @brief Order declaration.
 */

namespace logistics {

/// @brief Lifecycle state of an order.
enum class OrderStatus { Draft, Confirmed, InTransit, Delivered, Cancelled };
/// @brief Service priority of an order.
enum class OrderPriority { Standard, Express, Critical };

/**
 * @class Order
 * @brief Customer request to move cargo between two addresses.
 */
class Order {
    public:
    /**
     * @brief Creates a draft order.
     * @throws InvalidOrderException for empty identifiers or a negative price.
     */
    Order(std::string id, std::string clientId, std::string cargoId, Address origin,
          Address destination, int createdDay, double price, OrderPriority priority);

    /// @brief Virtual destructor for polymorphic order collections.
    virtual ~Order() = default;

    /// @brief Returns the order identifier.
    const std::string& Id() const { return id_; }

    /// @brief Returns the client identifier.
    const std::string& ClientId() const { return clientId_; }

    /// @brief Returns the cargo identifier.
    const std::string& CargoId() const { return cargoId_; }

    /// @brief Returns the pickup address.
    const Address& Origin() const { return origin_; }

    /// @brief Returns the delivery address.
    const Address& Destination() const { return destination_; }

    /// @brief Returns the creation day.
    int CreatedDay() const { return createdDay_; }

    /// @brief Returns the lifecycle status.
    OrderStatus Status() const { return status_; }

    /// @brief Returns the agreed price.
    double Price() const { return price_; }

    /// @brief Returns the service priority.
    OrderPriority Priority() const { return priority_; }

    /// @brief Confirms a draft order.
    void Confirm();

    /// @brief Starts transit for a confirmed order.
    void StartTransit();

    /// @brief Completes an order in transit.
    void Complete();

    /// @brief Cancels an order that is not delivered yet.
    void Cancel();

    /// @brief Checks whether the order still requires work.
    bool IsActive() const;

    /// @brief Builds a one-line order summary.
    std::string Describe() const;

    /// @brief Returns the order type name.
    virtual std::string TypeName() const { return "standard"; }

    protected:
    std::string id_;
    std::string clientId_;
    std::string cargoId_;
    Address origin_;
    Address destination_;
    int createdDay_;
    OrderStatus status_;
    double price_;
    OrderPriority priority_;
};

}  // namespace logistics
