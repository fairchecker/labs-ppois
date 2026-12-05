#include "logistics/hr_manager.hpp"

#include <algorithm>
#include <utility>

#include "logistics/hr_manager.hpp"
#include "logistics/person.hpp"
#include "logistics/employee.hpp"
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

constexpr double kMaxRating = 5.0;

constexpr double kMinBudget = 0.0;

}  // namespace

HRManager::HRManager(std::string id, std::string fullName, std::string phone, std::string email,
                     std::string employeeId, int hiredYear, double monthlySalary,
                     double trainingBudget, double minRating)
    : Employee(std::move(id), std::move(fullName), std::move(phone), std::move(email),
               std::move(employeeId), hiredYear, monthlySalary, "human resources"),
      trainingBudget_(trainingBudget),
      minRating_(minRating) {
    if (trainingBudget_ < kMinBudget || minRating_ < 0.0 || minRating_ > kMaxRating) {
        throw InvalidClientException("HR manager requires a valid budget and rating threshold");
    }
}

bool HRManager::CanHire(const Driver& driver) const {
    return driver.Rating() >= minRating_ &&
           driver.ExperienceYears() >= kMinDrivingExperienceYears;
}

void HRManager::AllocateTraining(double cost) {
    if (cost <= 0.0) {
        throw InvalidClientException("Training cost must be positive");
    }
    if (cost > trainingBudget_) {
        throw InsufficientFundsException("Training budget is insufficient");
    }
    trainingBudget_ -= cost;
}

}  // namespace logistics
