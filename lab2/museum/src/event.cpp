#include "museum/event.hpp"

#include <algorithm>
#include <utility>

#include "museum/exhibition.hpp"
#include "museum/constants.hpp"
#include "museum/exceptions.hpp"
#include "museum/exhibit.hpp"
#include "museum/ticket_office.hpp"

namespace museum {

Event::Event(std::string id, std::string name, int day, int capacity, double ticketPrice)
    : id_(std::move(id)),
      name_(std::move(name)),
      day_(day),
      capacity_(capacity),
      ticketPrice_(ticketPrice) {
    if (id_.empty() || name_.empty()) {
        throw InvalidExhibitionException("event id and name must not be empty");
    }
    if (day_ < 0 || capacity_ <= 0 || ticketPrice_ < 0.0) {
        throw InvalidExhibitionException("event day, capacity or price is invalid");
    }
}

int Event::SellTickets(int count) {
    if (count <= 0) {
        throw InvalidTicketException("ticket count must be positive");
    }
    if (ticketsSold_ + count > capacity_) {
        throw TicketSoldOutException("event capacity exceeded");
    }
    ticketsSold_ += count;
    return ticketsSold_;
}

bool Event::IsSoldOut() const { return ticketsSold_ >= capacity_; }

double Event::Revenue() const { return static_cast<double>(ticketsSold_) * ticketPrice_; }

}  // namespace museum
