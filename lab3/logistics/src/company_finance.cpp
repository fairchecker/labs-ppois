#include "logistics/company_finance.hpp"

#include <algorithm>
#include <utility>

#include "logistics/company_finance.hpp"
#include "logistics/invoice.hpp"
#include "logistics/payment.hpp"
#include "logistics/tariff.hpp"
#include "logistics/pricing_engine.hpp"
#include "logistics/insurance_policy.hpp"
#include "logistics/claim.hpp"
#include "logistics/tax_calculator.hpp"
#include "logistics/salary.hpp"
#include "logistics/exceptions.hpp"

namespace logistics {

namespace {

constexpr double kPercentScaleLocal = kFinancePercentScale;

}  // namespace

CompanyFinance::CompanyFinance(double balance, double revenue, double expenses,
                               double taxRatePercent)
    : balance_(balance),
      revenue_(revenue),
      expenses_(expenses),
      taxRatePercent_(taxRatePercent),
      taxPaid_(0.0) {
    const bool valuesValid = balance_ >= 0.0 && revenue_ >= 0.0 && expenses_ >= 0.0 &&
                             taxRatePercent_ >= 0.0 && taxRatePercent_ <= kPercentScaleLocal;
    if (!valuesValid) {
        throw InvalidPaymentException("Company finance has invalid monetary values");
    }
}

void CompanyFinance::RecordRevenue(double amount) {
    if (amount <= 0.0) {
        throw InvalidPaymentException("Revenue must be positive");
    }
    balance_ += amount;
    revenue_ += amount;
}

void CompanyFinance::RecordExpense(double amount) {
    if (amount <= 0.0) {
        throw InvalidPaymentException("Expense must be positive");
    }
    if (amount > balance_) {
        throw InsufficientFundsException("Expense exceeds the company balance");
    }
    balance_ -= amount;
    expenses_ += amount;
}

double CompanyFinance::GrossProfit() const { return revenue_ - expenses_; }

double CompanyFinance::TaxAmount() const {
    const double taxable = std::max(0.0, GrossProfit());
    const double accrued = taxable * taxRatePercent_ / kPercentScaleLocal;
    return std::max(0.0, accrued - taxPaid_);
}

double CompanyFinance::NetProfit() const { return GrossProfit() - taxPaid_ - TaxAmount(); }

void CompanyFinance::PayTax() {
    const double tax = TaxAmount();
    if (tax <= 0.0) {
        return;
    }
    if (tax > balance_) {
        throw InsufficientFundsException("Balance cannot cover the profit tax");
    }
    balance_ -= tax;
    taxPaid_ += tax;
}

bool CompanyFinance::IsSolvent() const { return balance_ >= TaxAmount(); }

}  // namespace logistics
