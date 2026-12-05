#include "logistics/client.hpp"

#include <utility>

#include "logistics/client.hpp"
#include "logistics/loyalty_program.hpp"
#include "logistics/customer_feedback.hpp"
#include "logistics/exceptions.hpp"

namespace logistics {

namespace {

constexpr double kMaxRating = 5.0;

}  // namespace

Client::Client(std::string id, std::string companyName, std::string contactPerson,
               double creditLimit, double balance, double rating)
    : id_(std::move(id)),
      companyName_(std::move(companyName)),
      contactPerson_(std::move(contactPerson)),
      creditLimit_(creditLimit),
      balance_(balance),
      rating_(rating) {
    const bool valuesValid = creditLimit_ >= 0.0 && rating_ >= 0.0 && rating_ <= kMaxRating;
    if (id_.empty() || companyName_.empty() || contactPerson_.empty() || !valuesValid) {
        throw InvalidClientException("Client has an invalid identifier, contact or financial value");
    }
}

bool Client::CanAfford(double amount) const {
    return amount >= 0.0 && amount <= balance_ + creditLimit_;
}

void Client::Charge(double amount) {
    if (amount <= 0.0) {
        throw InvalidClientException("Charge amount must be positive");
    }
    if (!CanAfford(amount)) {
        throw InsufficientFundsException("Charge exceeds the client credit limit");
    }
    balance_ -= amount;
}

void Client::TopUp(double amount) {
    if (amount <= 0.0) {
        throw InvalidClientException("Top-up amount must be positive");
    }
    balance_ += amount;
}

void Client::UpdateRating(double rating) {
    if (rating < 0.0 || rating > kMaxRating) {
        throw InvalidClientException("Client rating is out of range");
    }
    rating_ = rating;
}

bool Client::IsReliable() const {
    return rating_ >= kReliableClientRating && balance_ >= 0.0;
}

std::string Client::Describe() const {
    return companyName_ + " (" + id_ + "), balance " + std::to_string(balance_);
}

}  // namespace logistics
