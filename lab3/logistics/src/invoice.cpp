#include "logistics/invoice.hpp"

#include <algorithm>
#include <utility>

#include "logistics/invoice.hpp"
#include "logistics/payment.hpp"
#include "logistics/tariff.hpp"
#include "logistics/pricing_engine.hpp"
#include "logistics/insurance_policy.hpp"
#include "logistics/claim.hpp"
#include "logistics/company_finance.hpp"
#include "logistics/tax_calculator.hpp"
#include "logistics/salary.hpp"
#include "logistics/exceptions.hpp"

namespace logistics {

namespace {

constexpr int kFirstDay = 0;

}  // namespace

Invoice::Invoice(std::string id, std::string clientId, std::string orderId, double amount,
                 int issuedDay, int dueDay)
    : id_(std::move(id)),
      clientId_(std::move(clientId)),
      orderId_(std::move(orderId)),
      amount_(amount),
      issuedDay_(issuedDay),
      dueDay_(dueDay),
      paid_(false) {
    const bool daysValid = issuedDay_ >= kFirstDay && dueDay_ >= issuedDay_;
    if (id_.empty() || clientId_.empty() || orderId_.empty() || amount_ <= 0.0 || !daysValid) {
        throw InvalidPaymentException("Invoice has an invalid identifier, amount or due date");
    }
}

bool Invoice::IsOverdue(int currentDay) const { return !paid_ && currentDay > dueDay_; }

void Invoice::MarkPaid() {
    if (paid_) {
        throw InvalidPaymentException("Invoice is already paid");
    }
    paid_ = true;
}

int Invoice::DaysUntilDue(int currentDay) const { return std::max(0, dueDay_ - currentDay); }

std::string Invoice::Describe() const {
    const std::string state = paid_ ? "paid" : "unpaid";
    return id_ + " for " + clientId_ + ", " + std::to_string(amount_) + ", " + state;
}

}  // namespace logistics
