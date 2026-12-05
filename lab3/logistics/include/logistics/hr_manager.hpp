#pragma once

#include <string>
#include <vector>

#include "logistics/constants.hpp"

#include "logistics/driver.hpp"
#include "logistics/employee.hpp"

/**
 * @file hr_manager.hpp
 * @brief HRManager declaration.
 */

namespace logistics {

/**
 * @class HRManager
 * @brief Hires drivers and allocates the training budget.
 */
class HRManager : public Employee {
    public:
    /**
     * @brief Creates an HR manager.
     * @throws InvalidClientException for a negative budget or invalid rating threshold.
     */
    HRManager(std::string id, std::string fullName, std::string phone, std::string email,
              std::string employeeId, int hiredYear, double monthlySalary, double trainingBudget,
              double minRating);

    /// @brief Returns the remaining training budget.
    double TrainingBudget() const { return trainingBudget_; }

    /// @brief Returns the minimum rating required for hiring.
    double MinRating() const { return minRating_; }

    /**
     * @brief Checks whether a driver passes the hiring policy.
     * @param driver candidate driver.
     */
    bool CanHire(const Driver& driver) const;

    /**
     * @brief Spends money from the training budget.
     * @throws InsufficientFundsException when the budget is too small.
     */
    void AllocateTraining(double cost);

    /// @brief Returns the role name.
    std::string Role() const override { return "hr manager"; }

    private:
    double trainingBudget_;
    double minRating_;
};

}  // namespace logistics
