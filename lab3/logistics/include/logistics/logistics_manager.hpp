#pragma once

#include <string>
#include <vector>

#include "logistics/constants.hpp"

#include "logistics/employee.hpp"

/**
 * @file logistics_manager.hpp
 * @brief LogisticsManager declaration.
 */

namespace logistics {

/**
 * @class LogisticsManager
 * @brief Approves routes within a regional budget.
 */
class LogisticsManager : public Employee {
    public:
    /**
     * @brief Creates a logistics manager.
     * @throws InvalidClientException for an empty region or negative budget.
     */
    LogisticsManager(std::string id, std::string fullName, std::string phone, std::string email,
                     std::string employeeId, int hiredYear, double monthlySalary,
                     std::string region, double budgetLimit);

    /// @brief Returns the managed region.
    const std::string& Region() const { return region_; }

    /// @brief Returns the route budget limit.
    double BudgetLimit() const { return budgetLimit_; }

    /// @brief Returns the identifiers of approved routes.
    const std::vector<std::string>& ApprovedRouteIds() const { return approvedRouteIds_; }

    /**
     * @brief Approves a route when it fits the remaining budget.
     * @throws InvalidRouteException when the cost is invalid or exceeds the budget.
     */
    void ApproveRoute(const std::string& routeId, double cost);

    /// @brief Checks whether a cost fits the budget.
    bool IsWithinBudget(double cost) const;

    /// @brief Returns the number of approved routes.
    std::size_t ApprovedCount() const { return approvedRouteIds_.size(); }

    /// @brief Returns the role name.
    std::string Role() const override { return "logistics manager"; }

    private:
    std::string region_;
    double budgetLimit_;
    std::vector<std::string> approvedRouteIds_;
};

}  // namespace logistics
