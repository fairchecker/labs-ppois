#pragma once

#include <string>
#include <vector>

#include "logistics/constants.hpp"

#include "logistics/person.hpp"

/**
 * @file employee.hpp
 * @brief Employee declaration.
 */

namespace logistics {

/**
 * @class Employee
 * @brief Salaried person with seniority and role reporting.
 */
class Employee : public Person {
    public:
    /**
     * @brief Creates an employee.
     * @throws InvalidClientException when the departmental record is invalid.
     */
    Employee(std::string id, std::string fullName, std::string phone, std::string email,
             std::string employeeId, int hiredYear, double monthlySalary, std::string department);

    /// @brief Returns the payroll identifier.
    const std::string& EmployeeId() const { return employeeId_; }

    /// @brief Returns the hiring year.
    int HiredYear() const { return hiredYear_; }

    /// @brief Returns the monthly salary.
    double MonthlySalary() const { return monthlySalary_; }

    /// @brief Returns the department name.
    const std::string& Department() const { return department_; }

    /// @brief Returns twelve monthly salaries.
    double AnnualSalary() const;

    /**
     * @brief Raises the salary by a percentage.
     * @param percent raise in (0, 50].
     * @throws InvalidClientException when the percentage is out of range.
     */
    void Promote(double percent);

    /**
     * @brief Checks whether the employee has accumulated enough seniority.
     * @param currentYear current calendar year.
     * @param minYears minimum years of service.
     */
    bool IsSenior(int currentYear, int minYears) const;

    /// @brief Returns the role name implemented by derived classes.
    virtual std::string Role() const { return "employee"; }

    protected:
    std::string employeeId_;
    int hiredYear_;
    double monthlySalary_;
    std::string department_;
};

}  // namespace logistics
