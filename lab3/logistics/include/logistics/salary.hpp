#pragma once

#include <string>
#include <vector>

#include "logistics/constants.hpp"

/**
 * @file salary.hpp
 * @brief Salary declaration.
 */

namespace logistics {

/**
 * @class Salary
 * @brief Payroll record for one employee and month.
 */
class Salary {
    public:
    /**
     * @brief Creates a payroll record.
     * @throws InvalidPaymentException for an empty employee/period or invalid values.
     */
    Salary(std::string employeeId, double baseSalary, double bonusPercent, double deduction,
           std::string periodMonth);

    /// @brief Returns the employee identifier.
    const std::string& EmployeeId() const { return employeeId_; }

    /// @brief Returns the base salary.
    double BaseSalary() const { return baseSalary_; }

    /// @brief Returns the bonus percentage.
    double BonusPercent() const { return bonusPercent_; }

    /// @brief Returns the fixed deduction.
    double Deduction() const { return deduction_; }

    /// @brief Returns the payroll month.
    const std::string& PeriodMonth() const { return periodMonth_; }

    /// @brief Returns salary before deduction.
    double Gross() const;

    /// @brief Returns salary after deduction, never negative.
    double Net() const;

    /**
     * @brief Increases the bonus percentage.
     * @throws InvalidPaymentException when the resulting bonus is out of range.
     */
    void ApplyBonus(double percent);

    /// @brief Builds a one-line payroll summary.
    std::string Describe() const;

    private:
    std::string employeeId_;
    double baseSalary_;
    double bonusPercent_;
    double deduction_;
    std::string periodMonth_;
};

}  // namespace logistics
