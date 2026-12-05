#include "museum/ticket.hpp"

#include <algorithm>
#include <utility>

#include "museum/exhibition.hpp"
#include "museum/constants.hpp"
#include "museum/event.hpp"
#include "museum/exceptions.hpp"
#include "museum/exhibit.hpp"
#include "museum/ticket_office.hpp"

namespace museum {

Ticket::Ticket(std::string id, std::string visitorId, std::string type, double price, int day)
    : id_(std::move(id)),
      visitorId_(std::move(visitorId)),
      type_(std::move(type)),
      price_(price),
      day_(day) {
    if (id_.empty() || visitorId_.empty() || type_.empty()) {
        throw InvalidTicketException("ticket id, visitor id and type must not be empty");
    }
    if (price_ < 0.0 || day_ < 0) {
        throw InvalidTicketException("ticket price and day must not be negative");
    }
}

double Ticket::ApplyDiscount(double percent) {
    if (percent < kPercentMin || percent > kPercentMax) {
        throw InvalidTicketException("discount percent must be in [0, 100]");
    }
    price_ -= price_ * percent / kPercentMax;
    return price_;
}

bool Ticket::IsValidOn(int day) const { return day_ == day; }

bool Ticket::IsRefundable() const { return type_ != "vip"; }

bool Ticket::BelongsTo(const Visitor& visitor) const { return visitorId_ == visitor.Id(); }

}  // namespace museum
