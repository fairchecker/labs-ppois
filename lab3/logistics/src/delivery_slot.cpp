#include "logistics/delivery_slot.hpp"

#include <algorithm>
#include <utility>

#include "logistics/delivery_slot.hpp"
#include "logistics/order.hpp"
#include "logistics/express_order.hpp"
#include "logistics/bulk_order.hpp"
#include "logistics/shipment.hpp"
#include "logistics/order_registry.hpp"
#include "logistics/exceptions.hpp"

namespace logistics {

namespace {

constexpr int kHoursPerDayLocal = 24;

constexpr int kFirstHour = 0;

}  // namespace

DeliverySlot::DeliverySlot(std::string id, std::string orderId, int day, int startHour,
                           int endHour)
    : id_(std::move(id)),
      orderId_(std::move(orderId)),
      day_(day),
      startHour_(startHour),
      endHour_(endHour) {
    const bool windowValid = startHour_ >= kFirstHour && startHour_ < endHour_;
    if (id_.empty() || orderId_.empty() || day < 0 || !windowValid || endHour_ > kHoursPerDayLocal) {
        throw InvalidOrderException("Delivery slot requires a valid day and hour window");
    }
}

int DeliverySlot::DurationHours() const { return endHour_ - startHour_; }

bool DeliverySlot::Overlaps(const DeliverySlot& other) const {
    if (day_ != other.day_) {
        return false;
    }
    return startHour_ < other.endHour_ && other.startHour_ < endHour_;
}

bool DeliverySlot::ContainsHour(int day, int hour) const {
    return day_ == day && hour >= startHour_ && hour < endHour_;
}

}  // namespace logistics
