#include "museum/visitor.hpp"

#include <utility>

#include "museum/exceptions.hpp"
#include "museum/membership.hpp"

namespace museum {

Visitor::Visitor(std::string id, std::string fullName, int age, std::string ticketType,
                 double balance)
    : Person(std::move(id), std::move(fullName), age),
      ticketType_(std::move(ticketType)),
      balance_(balance) {
    if (ticketType_.empty()) {
        throw InvalidPersonException("ticket type must not be empty");
    }
    if (balance_ < 0.0) {
        throw InvalidPersonException("visitor balance must not be negative");
    }
}

std::string Visitor::Role() const { return "visitor"; }

bool Visitor::CanAfford(double amount) const {
    if (amount < 0.0) {
        throw InvalidPersonException("amount must not be negative");
    }
    return balance_ >= amount;
}

void Visitor::TopUp(double amount) {
    if (amount <= 0.0) {
        throw InvalidPersonException("top-up amount must be positive");
    }
    balance_ += amount;
}

double Visitor::ApplyDiscount(double price) const {
    if (price < 0.0) {
        throw InvalidTicketException("ticket price must not be negative");
    }
    if (ticketType_ == "child") {
        return price * (1.0 - kChildDiscount);
    }
    if (ticketType_ == "student") {
        return price * (1.0 - kStudentDiscount);
    }
    if (ticketType_ == "senior") {
        return price * (1.0 - kSeniorDiscount);
    }
    return price;
}

}  // namespace museum
