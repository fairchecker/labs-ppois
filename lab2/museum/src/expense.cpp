#include "museum/expense.hpp"

#include <utility>

#include "museum/budget.hpp"
#include "museum/constants.hpp"
#include "museum/donation.hpp"
#include "museum/exceptions.hpp"
#include "museum/exhibit.hpp"
#include "museum/grant.hpp"
#include "museum/insurance_policy.hpp"
#include "museum/invoice.hpp"
#include "museum/loan_agreement.hpp"
#include "museum/museum_shop.hpp"

namespace museum {

Expense::Expense(std::string id, std::string category, double amount, int day)
    : id_(std::move(id)),
      category_(std::move(category)),
      amount_(amount),
      day_(day),
      status_("pending") {
    if (id_.empty() || category_.empty()) {
        throw InvalidBudgetException("expense id and category must not be empty");
    }
    if (amount_ < 0.0 || day_ < 0) {
        throw InvalidBudgetException("expense amount and day must not be negative");
    }
}

void Expense::Approve() {
    if (!IsPending()) {
        throw InvalidBudgetException("only pending expenses can be approved");
    }
    status_ = "approved";
}

void Expense::Reject() {
    if (!IsPending()) {
        throw InvalidBudgetException("only pending expenses can be rejected");
    }
    status_ = "rejected";
}

void Expense::ChargeTo(Budget& budget) const {
    if (status_ != "approved") {
        throw InvalidBudgetException("only approved expenses can be charged");
    }
    budget.Spend(amount_);
}

}  // namespace museum
