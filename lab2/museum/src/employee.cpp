#include "museum/employee.hpp"

#include <utility>

#include "museum/constants.hpp"
#include "museum/exceptions.hpp"

namespace museum {

Employee::Employee(std::string id, std::string fullName, int age, double monthlySalary,
                   int hiredYear, std::string departmentId)
    : Person(std::move(id), std::move(fullName), age),
      monthlySalary_(monthlySalary),
      hiredYear_(hiredYear),
      departmentId_(std::move(departmentId)) {
    if (monthlySalary_ < 0.0) {
        throw InvalidPersonException("employee salary must not be negative");
    }
    if (hiredYear_ < kEarliestHireYear) {
        throw InvalidPersonException("employee hire year is implausible");
    }
    if (departmentId_.empty()) {
        throw InvalidPersonException("employee department id must not be empty");
    }
}

double Employee::AnnualSalary() const { return monthlySalary_ * 12.0; }

void Employee::Promote(double percent) {
    if (percent <= kPercentMin || percent > kMaxPromotionPercent) {
        throw InvalidPersonException("promotion percent must be in (0, 50]");
    }
    monthlySalary_ += monthlySalary_ * percent / kPercentMax;
}

bool Employee::IsSenior(int currentYear) const { return currentYear - hiredYear_ >= kSeniorYears; }

std::string Employee::Role() const { return "employee"; }

}  // namespace museum
