#include "museum/budget.hpp"

#include <utility>

#include "museum/constants.hpp"
#include "museum/donation.hpp"
#include "museum/exceptions.hpp"
#include "museum/exhibit.hpp"
#include "museum/expense.hpp"
#include "museum/grant.hpp"
#include "museum/insurance_policy.hpp"
#include "museum/invoice.hpp"
#include "museum/loan_agreement.hpp"
#include "museum/museum_shop.hpp"

namespace museum {

Budget::Budget(double totalAmount, std::string category)
    : totalAmount_(totalAmount), category_(std::move(category)) {
    if (totalAmount_ < 0.0) {
        throw InvalidBudgetException("budget amount must not be negative");
    }
    if (category_.empty()) {
        throw InvalidBudgetException("budget category must not be empty");
    }
}

void Budget::Allocate(double amount) {
    if (amount <= 0.0) {
        throw InvalidBudgetException("allocation must be positive");
    }
    totalAmount_ += amount;
}

void Budget::Spend(double amount) {
    if (amount <= 0.0) {
        throw InvalidBudgetException("spending amount must be positive");
    }
    if (amount > Remaining()) {
        throw BudgetExceededException("spending exceeds the remaining budget");
    }
    spentAmount_ += amount;
}

double Budget::Remaining() const { return totalAmount_ - spentAmount_; }

bool Budget::IsOverBudget() const { return spentAmount_ > totalAmount_; }

}  // namespace museum
