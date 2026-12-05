#include "logistics/employee.hpp"

#include <algorithm>
#include <utility>

#include "logistics/employee.hpp"
#include "logistics/person.hpp"
#include "logistics/driver.hpp"
#include "logistics/dispatcher.hpp"
#include "logistics/logistics_manager.hpp"
#include "logistics/warehouse_manager.hpp"
#include "logistics/mechanic.hpp"
#include "logistics/hr_manager.hpp"
#include "logistics/accountant.hpp"
#include "logistics/exceptions.hpp"

namespace logistics {

namespace {

constexpr int kMinHiringYear = 1900;

constexpr int kMaxHiringYear = 2100;

constexpr int kMonthsPerYear = 12;

constexpr double kMaxPromotionPercent = 50.0;

bool IsValidYear(int year) { return year >= kMinHiringYear && year <= kMaxHiringYear; }

}  // namespace

Employee::Employee(std::string id, std::string fullName, std::string phone, std::string email,
                   std::string employeeId, int hiredYear, double monthlySalary,
                   std::string department)
    : Person(std::move(id), std::move(fullName), std::move(phone), std::move(email)),
      employeeId_(std::move(employeeId)),
      hiredYear_(hiredYear),
      monthlySalary_(monthlySalary),
      department_(std::move(department)) {
    if (employeeId_.empty() || department_.empty() || !IsValidYear(hiredYear_) ||
        monthlySalary_ < 0.0) {
        throw InvalidClientException("Employee has an invalid payroll record");
    }
}

double Employee::AnnualSalary() const { return monthlySalary_ * kMonthsPerYear; }

void Employee::Promote(double percent) {
    if (percent <= 0.0 || percent > kMaxPromotionPercent) {
        throw InvalidClientException("Promotion percentage is out of range");
    }
    monthlySalary_ += monthlySalary_ * (percent / kPercentScale);
}

bool Employee::IsSenior(int currentYear, int minYears) const {
    if (currentYear < hiredYear_ || minYears < 0) {
        return false;
    }
    return currentYear - hiredYear_ >= minYears;
}

}  // namespace logistics
