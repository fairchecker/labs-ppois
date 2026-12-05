#include "logistics/payment.hpp"

#include <algorithm>
#include <utility>

#include "logistics/payment.hpp"
#include "logistics/invoice.hpp"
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

Payment::Payment(std::string id, std::string invoiceId, double amount, PaymentMethod method,
                 int paidDay, std::string reference)
    : id_(std::move(id)),
      invoiceId_(std::move(invoiceId)),
      amount_(amount),
      method_(method),
      paidDay_(paidDay),
      reference_(std::move(reference)) {
    if (id_.empty() || invoiceId_.empty() || amount_ <= 0.0 || paidDay_ < kFirstDay ||
        reference_.empty()) {
        throw InvalidPaymentException("Payment has an invalid identifier, amount or day");
    }
}

bool Payment::IsComplete(double expectedAmount) const {
    return expectedAmount > 0.0 && amount_ >= expectedAmount;
}

bool Payment::IsRefundable(int currentDay, int windowDays) const {
    if (windowDays < 0 || currentDay < paidDay_) {
        return false;
    }
    return currentDay - paidDay_ <= windowDays;
}

std::string Payment::MethodName() const {
    switch (method_) {
        case PaymentMethod::Card:
            return "card";
        case PaymentMethod::BankTransfer:
            return "bank transfer";
        case PaymentMethod::Cash:
            return "cash";
        case PaymentMethod::Credit:
            return "credit";
    }
    return "unknown";
}

std::string Payment::Describe() const {
    return id_ + " for invoice " + invoiceId_ + " by " + MethodName() + ", " +
           std::to_string(amount_);
}

}  // namespace logistics
