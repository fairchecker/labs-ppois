#include "logistics/express_order.hpp"

#include <algorithm>
#include <utility>

#include "logistics/express_order.hpp"
#include "logistics/order.hpp"
#include "logistics/bulk_order.hpp"
#include "logistics/shipment.hpp"
#include "logistics/delivery_slot.hpp"
#include "logistics/order_registry.hpp"
#include "logistics/exceptions.hpp"

namespace logistics {

namespace {

constexpr double kPercentScaleLocal = 100.0;

}  // namespace

ExpressOrder::ExpressOrder(std::string id, std::string clientId, std::string cargoId, Address origin,
                           Address destination, int createdDay, double price, int deadlineDay,
                           double surchargePercent)
    : Order(std::move(id), std::move(clientId), std::move(cargoId), std::move(origin),
            std::move(destination), createdDay, price, OrderPriority::Express),
      deadlineDay_(deadlineDay),
      surchargePercent_(surchargePercent) {
    if (deadlineDay_ < createdDay || surchargePercent_ <= 0.0) {
        throw InvalidOrderException("Express order requires a future deadline and positive surcharge");
    }
}

bool ExpressOrder::IsLate(int currentDay) const {
    return status_ != OrderStatus::Delivered && currentDay > deadlineDay_;
}

double ExpressOrder::ApplySurcharge(double basePrice) const {
    if (basePrice < 0.0) {
        throw InvalidOrderException("Base price cannot be negative");
    }
    return basePrice * (1.0 + surchargePercent_ / kPercentScaleLocal);
}

}  // namespace logistics
