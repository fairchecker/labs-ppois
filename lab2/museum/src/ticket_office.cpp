#include "museum/ticket_office.hpp"

#include <algorithm>
#include <utility>

#include "museum/exhibition.hpp"
#include "museum/constants.hpp"
#include "museum/event.hpp"
#include "museum/exceptions.hpp"
#include "museum/exhibit.hpp"

namespace museum {

TicketOffice::TicketOffice(int dailyCapacity) : dailyCapacity_(dailyCapacity) {
    if (dailyCapacity_ <= 0) {
        throw InvalidTicketException("ticket office capacity must be positive");
    }
}

Ticket TicketOffice::SellTicket(Visitor& visitor, const std::string& type, double basePrice,
                                int day) {
    if (tickets_.size() >= static_cast<std::size_t>(dailyCapacity_)) {
        throw TicketSoldOutException("ticket office capacity reached");
    }
    const double price = visitor.ApplyDiscount(basePrice);
    Ticket ticket("T" + std::to_string(nextTicketNumber_), visitor.Id(), type, price, day);
    ++nextTicketNumber_;
    dailyRevenue_ += price;
    tickets_.push_back(ticket);
    return ticket;
}

bool TicketOffice::Refund(const std::string& ticketId) {
    const auto match = std::find_if(tickets_.begin(), tickets_.end(),
                                    [&ticketId](const Ticket& ticket) {
                                        return ticket.Id() == ticketId;
                                    });
    if (match == tickets_.end() || !match->IsRefundable()) {
        return false;
    }
    dailyRevenue_ -= match->Price();
    tickets_.erase(match);
    return true;
}

double TicketOffice::RevenueForDay(int day) const {
    double revenue = 0.0;
    for (const Ticket& ticket : tickets_) {
        if (ticket.IsValidOn(day)) {
            revenue += ticket.Price();
        }
    }
    return revenue;
}

}  // namespace museum
