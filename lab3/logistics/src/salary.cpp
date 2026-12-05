#include "logistics/salary.hpp"

#include <algorithm>
#include <utility>

#include "logistics/salary.hpp"
#include "logistics/invoice.hpp"
#include "logistics/payment.hpp"
#include "logistics/tariff.hpp"
#include "logistics/pricing_engine.hpp"
#include "logistics/insurance_policy.hpp"
#include "logistics/claim.hpp"
#include "logistics/company_finance.hpp"
#include "logistics/tax_calculator.hpp"
#include "logistics/exceptions.hpp"

namespace logistics {

namespace {

constexpr double kPercentScaleLocal = kFinancePercentScale;

constexpr double kMaxBonusPercent = 100.0;

}  // namespace

Salary::Salary(std::string employeeId, double baseSalary, double bonusPercent, double deduction,
               std::string periodMonth)
    : employeeId_(std::move(employeeId)),
      baseSalary_(baseSalary),
      bonusPercent_(bonusPercent),
      deduction_(deduction),
      periodMonth_(std::move(periodMonth)) {
    const bool valuesValid = baseSalary_ >= 0.0 && bonusPercent_ >= 0.0 &&
                             bonusPercent_ <= kMaxBonusPercent && deduction_ >= 0.0;
    if (employeeId_.empty() || periodMonth_.empty() || !valuesValid) {
        throw InvalidPaymentException("Salary has an invalid employee, period or value");
    }
}

double Salary::Gross() const { return baseSalary_ * (1.0 + bonusPercent_ / kPercentScaleLocal); }

double Salary::Net() const {
    const double gross = Gross();
    return std::max(0.0, gross - deduction_);
}

void Salary::ApplyBonus(double percent) {
    const double updated = bonusPercent_ + percent;
    if (percent <= 0.0 || updated > kMaxBonusPercent) {
        throw InvalidPaymentException("Updated bonus percentage is out of range");
    }
    bonusPercent_ = updated;
}

std::string Salary::Describe() const {
    return employeeId_ + " " + periodMonth_ + ", net " + std::to_string(Net());
}

}  // namespace logistics
