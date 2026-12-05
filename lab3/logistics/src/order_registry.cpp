#include "logistics/order_registry.hpp"

#include <algorithm>
#include <utility>

#include "logistics/order_registry.hpp"
#include "logistics/order.hpp"
#include "logistics/express_order.hpp"
#include "logistics/bulk_order.hpp"
#include "logistics/shipment.hpp"
#include "logistics/delivery_slot.hpp"
#include "logistics/exceptions.hpp"

namespace logistics {

void OrderRegistry::Place(std::unique_ptr<Order> order) {
    if (!order) {
        throw InvalidOrderException("Cannot register an empty order");
    }
    if (Find(order->Id()) != nullptr) {
        throw InvalidOrderException("Order identifier is already registered");
    }
    orders_.push_back(std::move(order));
}

Order* OrderRegistry::Find(const std::string& orderId) {
    for (const std::unique_ptr<Order>& order : orders_) {
        if (order->Id() == orderId) {
            return order.get();
        }
    }
    return nullptr;
}

Order& OrderRegistry::Require(const std::string& orderId) {
    Order* order = Find(orderId);
    if (order == nullptr) {
        throw OrderNotFoundException("Order not found: " + orderId);
    }
    return *order;
}

std::vector<Order*> OrderRegistry::ByStatus(OrderStatus status) {
    std::vector<Order*> matching;
    for (const std::unique_ptr<Order>& order : orders_) {
        if (order->Status() == status) {
            matching.push_back(order.get());
        }
    }
    return matching;
}

bool OrderRegistry::Remove(const std::string& orderId) {
    const auto found = std::find_if(
        orders_.begin(), orders_.end(),
        [&orderId](const std::unique_ptr<Order>& order) { return order->Id() == orderId; });
    if (found == orders_.end()) {
        return false;
    }
    orders_.erase(found);
    return true;
}

std::size_t OrderRegistry::ActiveCount() const {
    const auto active = std::count_if(
        orders_.begin(), orders_.end(),
        [](const std::unique_ptr<Order>& order) { return order->IsActive(); });
    return static_cast<std::size_t>(active);
}

double OrderRegistry::TotalValue() const {
    double total = 0.0;
    for (const std::unique_ptr<Order>& order : orders_) {
        total += order->Price();
    }
    return total;
}

}  // namespace logistics
