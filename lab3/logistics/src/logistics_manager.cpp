#include "logistics/logistics_manager.hpp"

#include <algorithm>
#include <utility>

#include "logistics/logistics_manager.hpp"
#include "logistics/person.hpp"
#include "logistics/employee.hpp"
#include "logistics/driver.hpp"
#include "logistics/dispatcher.hpp"
#include "logistics/warehouse_manager.hpp"
#include "logistics/mechanic.hpp"
#include "logistics/hr_manager.hpp"
#include "logistics/accountant.hpp"
#include "logistics/exceptions.hpp"

namespace logistics {

namespace {

constexpr double kMinBudget = 0.0;

}  // namespace

LogisticsManager::LogisticsManager(std::string id, std::string fullName, std::string phone,
                                   std::string email, std::string employeeId, int hiredYear,
                                   double monthlySalary, std::string region, double budgetLimit)
    : Employee(std::move(id), std::move(fullName), std::move(phone), std::move(email),
               std::move(employeeId), hiredYear, monthlySalary, "logistics"),
      region_(std::move(region)),
      budgetLimit_(budgetLimit) {
    if (region_.empty() || budgetLimit_ < kMinBudget) {
        throw InvalidClientException("Logistics manager requires a region and non-negative budget");
    }
}

void LogisticsManager::ApproveRoute(const std::string& routeId, double cost) {
    if (routeId.empty() || cost <= 0.0) {
        throw InvalidRouteException("Route approval requires an identifier and positive cost");
    }
    if (!IsWithinBudget(cost)) {
        throw InvalidRouteException("Route cost exceeds the regional budget");
    }
    const auto found = std::find(approvedRouteIds_.begin(), approvedRouteIds_.end(), routeId);
    if (found != approvedRouteIds_.end()) {
        throw InvalidRouteException("Route is already approved");
    }
    approvedRouteIds_.push_back(routeId);
}

bool LogisticsManager::IsWithinBudget(double cost) const {
    return cost > 0.0 && cost <= budgetLimit_;
}

}  // namespace logistics
