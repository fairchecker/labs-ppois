#include "logistics/tax_calculator.hpp"

#include <algorithm>
#include <utility>

#include "logistics/tax_calculator.hpp"
#include "logistics/invoice.hpp"
#include "logistics/payment.hpp"
#include "logistics/tariff.hpp"
#include "logistics/pricing_engine.hpp"
#include "logistics/insurance_policy.hpp"
#include "logistics/claim.hpp"
#include "logistics/company_finance.hpp"
#include "logistics/salary.hpp"
#include "logistics/exceptions.hpp"

namespace logistics {

namespace {

constexpr double kPercentScaleLocal = kFinancePercentScale;

}  // namespace

TaxCalculator::TaxCalculator(double ratePercent, double deduction)
    : ratePercent_(ratePercent), deduction_(deduction) {
    if (ratePercent_ < 0.0 || ratePercent_ > kPercentScaleLocal || deduction_ < 0.0) {
        throw InvalidTariffException("Tax calculator requires a valid rate and deduction");
    }
}

double TaxCalculator::TaxFor(double income) const {
    if (income < 0.0) {
        throw InvalidTariffException("Income cannot be negative");
    }
    const double taxable = std::max(0.0, income - deduction_);
    return taxable * ratePercent_ / kPercentScaleLocal;
}

double TaxCalculator::EffectiveRate(double income) const {
    if (income <= 0.0) {
        return 0.0;
    }
    return TaxFor(income) / income * kPercentScaleLocal;
}

}  // namespace logistics
