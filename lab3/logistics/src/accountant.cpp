#include "logistics/accountant.hpp"

#include <algorithm>
#include <utility>

#include "logistics/accountant.hpp"
#include "logistics/person.hpp"
#include "logistics/employee.hpp"
#include "logistics/driver.hpp"
#include "logistics/dispatcher.hpp"
#include "logistics/logistics_manager.hpp"
#include "logistics/warehouse_manager.hpp"
#include "logistics/mechanic.hpp"
#include "logistics/hr_manager.hpp"
#include "logistics/exceptions.hpp"

namespace logistics {

namespace {

constexpr double kMinBudget = 0.0;

constexpr double kMaxTaxRatePercent = 100.0;

}  // namespace

Accountant::Accountant(std::string id, std::string fullName, std::string phone, std::string email,
                       std::string employeeId, int hiredYear, double monthlySalary,
                       double taxRatePercent)
    : Employee(std::move(id), std::move(fullName), std::move(phone), std::move(email),
               std::move(employeeId), hiredYear, monthlySalary, "finance"),
      taxRatePercent_(taxRatePercent),
      processedInvoices_(0) {
    if (taxRatePercent_ < kMinBudget || taxRatePercent_ > kMaxTaxRatePercent) {
        throw InvalidClientException("Accountant tax rate is out of range");
    }
}

double Accountant::NetAmount(double grossAmount) const {
    if (grossAmount < 0.0) {
        throw InvalidClientException("Gross amount cannot be negative");
    }
    return grossAmount * (1.0 - taxRatePercent_ / kPercentScale);
}

void Accountant::RegisterInvoice() { ++processedInvoices_; }

}  // namespace logistics
