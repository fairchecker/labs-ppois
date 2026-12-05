#include "logistics/insurance_policy.hpp"

#include <algorithm>
#include <utility>

#include "logistics/insurance_policy.hpp"
#include "logistics/invoice.hpp"
#include "logistics/payment.hpp"
#include "logistics/tariff.hpp"
#include "logistics/pricing_engine.hpp"
#include "logistics/claim.hpp"
#include "logistics/company_finance.hpp"
#include "logistics/tax_calculator.hpp"
#include "logistics/salary.hpp"
#include "logistics/exceptions.hpp"

namespace logistics {

namespace {

constexpr double kMinimumMonths = 1.0;

constexpr int kFirstDay = 0;

}  // namespace

InsurancePolicy::InsurancePolicy(std::string id, std::string vehicleId, std::string provider,
                                 double monthlyPremium, double coverageAmount, int validUntilDay)
    : id_(std::move(id)),
      vehicleId_(std::move(vehicleId)),
      provider_(std::move(provider)),
      monthlyPremium_(monthlyPremium),
      coverageAmount_(coverageAmount),
      validUntilDay_(validUntilDay) {
    const bool valuesValid = monthlyPremium_ >= 0.0 && coverageAmount_ > 0.0 && validUntilDay_ >= 0;
    if (id_.empty() || vehicleId_.empty() || provider_.empty() || !valuesValid) {
        throw InsuranceClaimException("Insurance policy has an invalid identifier or value");
    }
}

double InsurancePolicy::PremiumFor(int months) const {
    if (months < static_cast<int>(kMinimumMonths)) {
        throw InsuranceClaimException("Insurance period must be at least one month");
    }
    return monthlyPremium_ * static_cast<double>(months);
}

bool InsurancePolicy::Covers(double amount) const {
    return amount >= 0.0 && amount <= coverageAmount_;
}

bool InsurancePolicy::IsValidOn(int day) const { return day >= kFirstDay && day <= validUntilDay_; }

double InsurancePolicy::ClaimRatio(double amount) const {
    if (!Covers(amount)) {
        throw InsuranceClaimException("Claim amount exceeds the policy coverage");
    }
    return amount / coverageAmount_;
}

}  // namespace logistics
