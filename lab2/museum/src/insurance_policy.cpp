#include "museum/insurance_policy.hpp"

#include <utility>

#include "museum/budget.hpp"
#include "museum/constants.hpp"
#include "museum/donation.hpp"
#include "museum/exceptions.hpp"
#include "museum/exhibit.hpp"
#include "museum/expense.hpp"
#include "museum/grant.hpp"
#include "museum/invoice.hpp"
#include "museum/loan_agreement.hpp"
#include "museum/museum_shop.hpp"

namespace museum {

InsurancePolicy::InsurancePolicy(std::string exhibitId, std::string provider, double premium,
                                 double coverage)
    : exhibitId_(std::move(exhibitId)),
      provider_(std::move(provider)),
      premium_(premium),
      coverage_(coverage) {
    if (exhibitId_.empty() || provider_.empty()) {
        throw InsuranceException("policy exhibit id and provider must not be empty");
    }
    if (premium_ < 0.0 || coverage_ < 0.0) {
        throw InsuranceException("policy premium and coverage must not be negative");
    }
}

bool InsurancePolicy::IsUnderinsured(double exhibitValue) const {
    return coverage_ < exhibitValue;
}

double InsurancePolicy::Claim(double damage) {
    if (damage <= 0.0) {
        throw InsuranceException("claim amount must be positive");
    }
    if (damage > coverage_) {
        throw InsuranceException("claim exceeds the remaining coverage");
    }
    coverage_ -= damage;
    return damage;
}

void InsurancePolicy::Renew(double extraCoverage) {
    if (extraCoverage <= 0.0) {
        throw InsuranceException("extra coverage must be positive");
    }
    coverage_ += extraCoverage;
}

bool InsurancePolicy::Covers(const Exhibit& exhibit) const {
    return exhibitId_ == exhibit.Id();
}

}  // namespace museum
