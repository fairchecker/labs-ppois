#include "museum/grant.hpp"

#include <utility>

#include "museum/budget.hpp"
#include "museum/constants.hpp"
#include "museum/donation.hpp"
#include "museum/exceptions.hpp"
#include "museum/exhibit.hpp"
#include "museum/expense.hpp"
#include "museum/insurance_policy.hpp"
#include "museum/invoice.hpp"
#include "museum/loan_agreement.hpp"
#include "museum/museum_shop.hpp"

namespace museum {

Grant::Grant(std::string title, double amount, int deadlineDay)
    : title_(std::move(title)), amount_(amount), deadlineDay_(deadlineDay) {
    if (title_.empty()) {
        throw InvalidBudgetException("grant title must not be empty");
    }
    if (amount_ < 0.0 || deadlineDay_ < 0) {
        throw InvalidBudgetException("grant amount and deadline must not be negative");
    }
}

bool Grant::Apply() { return !awarded_; }

bool Grant::IsExpired(int currentDay) const { return currentDay > deadlineDay_; }

void Grant::Award() {
    if (awarded_) {
        throw InvalidBudgetException("grant already awarded");
    }
    if (amount_ <= 0.0) {
        throw InvalidBudgetException("grant has no value");
    }
    awarded_ = true;
}

void Grant::ApplyToBudget(Budget& budget) const {
    if (!awarded_) {
        throw InvalidBudgetException("only awarded grants can fund a budget");
    }
    budget.Allocate(amount_);
}

}  // namespace museum
