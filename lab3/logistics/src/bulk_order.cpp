#include "logistics/bulk_order.hpp"

#include <algorithm>
#include <utility>

#include "logistics/bulk_order.hpp"
#include "logistics/order.hpp"
#include "logistics/express_order.hpp"
#include "logistics/shipment.hpp"
#include "logistics/delivery_slot.hpp"
#include "logistics/order_registry.hpp"
#include "logistics/exceptions.hpp"

namespace logistics {

BulkOrder::BulkOrder(std::string id, std::string clientId, std::string cargoId, Address origin,
                     Address destination, int createdDay, double price, bool requiresCrane,
                     double loadingHours)
    : Order(std::move(id), std::move(clientId), std::move(cargoId), std::move(origin),
            std::move(destination), createdDay, price, OrderPriority::Standard),
      requiresCrane_(requiresCrane),
      loadingHours_(loadingHours) {
    if (loadingHours_ <= 0.0) {
        throw InvalidOrderException("Bulk order requires positive loading hours");
    }
}

double BulkOrder::LoadingCost(double hourlyRate) const {
    if (hourlyRate <= 0.0) {
        throw InvalidOrderException("Loading hourly rate must be positive");
    }
    return loadingHours_ * hourlyRate;
}

double BulkOrder::TotalHandlingCost(double hourlyRate, double craneFee) const {
    if (craneFee < 0.0) {
        throw InvalidOrderException("Crane fee cannot be negative");
    }
    const double loadingCost = LoadingCost(hourlyRate);
    if (!requiresCrane_) {
        return loadingCost;
    }
    return loadingCost + craneFee;
}

}  // namespace logistics
