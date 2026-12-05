#include "logistics/order.hpp"

#include <algorithm>
#include <utility>

#include "logistics/order.hpp"
#include "logistics/express_order.hpp"
#include "logistics/bulk_order.hpp"
#include "logistics/shipment.hpp"
#include "logistics/delivery_slot.hpp"
#include "logistics/order_registry.hpp"
#include "logistics/exceptions.hpp"

namespace logistics {

namespace {

bool IsActiveStatus(OrderStatus status) {
    return status == OrderStatus::Confirmed || status == OrderStatus::InTransit;
}

}  // namespace

Order::Order(std::string id, std::string clientId, std::string cargoId, Address origin,
             Address destination, int createdDay, double price, OrderPriority priority)
    : id_(std::move(id)),
      clientId_(std::move(clientId)),
      cargoId_(std::move(cargoId)),
      origin_(std::move(origin)),
      destination_(std::move(destination)),
      createdDay_(createdDay),
      status_(OrderStatus::Draft),
      price_(price),
      priority_(priority) {
    const bool priceValid = price_ >= 0.0 && price_ <= kMaxOrderPrice;
    if (id_.empty() || clientId_.empty() || cargoId_.empty() || createdDay_ < 0 || !priceValid) {
        throw InvalidOrderException("Order has an invalid identifier, day or price");
    }
}

void Order::Confirm() {
    if (status_ != OrderStatus::Draft) {
        throw InvalidOrderException("Only a draft order can be confirmed");
    }
    status_ = OrderStatus::Confirmed;
}

void Order::StartTransit() {
    if (status_ != OrderStatus::Confirmed) {
        throw InvalidOrderException("Only a confirmed order can start transit");
    }
    status_ = OrderStatus::InTransit;
}

void Order::Complete() {
    if (status_ != OrderStatus::InTransit) {
        throw InvalidOrderException("Only an order in transit can be completed");
    }
    status_ = OrderStatus::Delivered;
}

void Order::Cancel() {
    if (status_ == OrderStatus::Delivered || status_ == OrderStatus::Cancelled) {
        throw InvalidOrderException("A delivered or cancelled order cannot be cancelled");
    }
    status_ = OrderStatus::Cancelled;
}

bool Order::IsActive() const { return IsActiveStatus(status_); }

std::string Order::Describe() const {
    return TypeName() + " order " + id_ + " for " + clientId_ + ", price " + std::to_string(price_);
}

}  // namespace logistics
