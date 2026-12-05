#include "museum/donation.hpp"

#include <utility>

#include "museum/budget.hpp"
#include "museum/constants.hpp"
#include "museum/exceptions.hpp"
#include "museum/exhibit.hpp"
#include "museum/expense.hpp"
#include "museum/grant.hpp"
#include "museum/insurance_policy.hpp"
#include "museum/invoice.hpp"
#include "museum/loan_agreement.hpp"
#include "museum/museum_shop.hpp"

namespace museum {

Donation::Donation(std::string donorName, double amount, std::string purpose, bool anonymous)
    : donorName_(std::move(donorName)),
      amount_(amount),
      purpose_(std::move(purpose)),
      anonymous_(anonymous) {
    if (donorName_.empty() || purpose_.empty()) {
        throw InvalidBudgetException("donor name and purpose must not be empty");
    }
    if (amount_ <= 0.0) {
        throw InvalidBudgetException("donation amount must be positive");
    }
}

bool Donation::IsLarge() const { return amount_ >= kLargeDonation; }

std::string Donation::DisplayName() const { return anonymous_ ? "Anonymous" : donorName_; }

void Donation::ApplyToBudget(Budget& budget) const { budget.Allocate(amount_); }

}  // namespace museum
