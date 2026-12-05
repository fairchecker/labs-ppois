#include "museum/invoice.hpp"

#include <utility>

#include "museum/budget.hpp"
#include "museum/constants.hpp"
#include "museum/donation.hpp"
#include "museum/exceptions.hpp"
#include "museum/exhibit.hpp"
#include "museum/expense.hpp"
#include "museum/grant.hpp"
#include "museum/insurance_policy.hpp"
#include "museum/loan_agreement.hpp"
#include "museum/museum_shop.hpp"

namespace museum {

Invoice::Invoice(std::string id, std::string vendor, double amount, int dueDay)
    : id_(std::move(id)), vendor_(std::move(vendor)), amount_(amount), dueDay_(dueDay) {
    if (id_.empty() || vendor_.empty()) {
        throw InvalidBudgetException("invoice id and vendor must not be empty");
    }
    if (amount_ < 0.0 || dueDay_ < 0) {
        throw InvalidBudgetException("invoice amount and due day must not be negative");
    }
}

void Invoice::Pay(double amount) {
    if (amount <= 0.0 || amount > Amount() - paidAmount_) {
        throw InvalidBudgetException("invoice payment is invalid");
    }
    paidAmount_ += amount;
}

bool Invoice::IsOverdue(int currentDay) const {
    return !IsFullyPaid() && currentDay > dueDay_;
}

bool Invoice::IsFullyPaid() const { return paidAmount_ >= amount_; }

}  // namespace museum
