#include "museum/loan_agreement.hpp"

#include <utility>

#include "museum/budget.hpp"
#include "museum/constants.hpp"
#include "museum/donation.hpp"
#include "museum/exceptions.hpp"
#include "museum/exhibit.hpp"
#include "museum/expense.hpp"
#include "museum/grant.hpp"
#include "museum/insurance_policy.hpp"
#include "museum/invoice.hpp"
#include "museum/museum_shop.hpp"

namespace museum {

LoanAgreement::LoanAgreement(std::string exhibitId, std::string borrower, int startDay,
                             int endDay, double dailyFee)
    : exhibitId_(std::move(exhibitId)),
      borrower_(std::move(borrower)),
      startDay_(startDay),
      endDay_(endDay),
      dailyFee_(dailyFee) {
    if (exhibitId_.empty() || borrower_.empty()) {
        throw LoanException("loan exhibit id and borrower must not be empty");
    }
    if (startDay_ < 0 || endDay_ < startDay_ || dailyFee_ < 0.0) {
        throw LoanException("loan dates or fee are invalid");
    }
}

bool LoanAgreement::IsActiveOn(int day) const { return day >= startDay_ && day <= endDay_; }

double LoanAgreement::CalculateFee() const {
    const int durationDays = endDay_ - startDay_ + 1;
    return static_cast<double>(durationDays) * dailyFee_;
}

void LoanAgreement::Extend(int days) {
    if (days <= 0) {
        throw LoanException("loan extension must be positive");
    }
    endDay_ += days;
}

bool LoanAgreement::Covers(const Exhibit& exhibit) const {
    return exhibitId_ == exhibit.Id();
}

}  // namespace museum
