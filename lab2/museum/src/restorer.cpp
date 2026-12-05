#include "museum/restorer.hpp"

#include <utility>

#include "museum/curator.hpp"
#include "museum/exceptions.hpp"
#include "museum/guide.hpp"
#include "museum/researcher.hpp"

namespace museum {

Restorer::Restorer(std::string id, std::string fullName, int age, double monthlySalary,
                   int hiredYear, std::string departmentId, std::string specialization)
    : Employee(std::move(id), std::move(fullName), age, monthlySalary, hiredYear,
               std::move(departmentId)),
      specialization_(std::move(specialization)) {}

std::string Restorer::Role() const { return "restorer"; }

bool Restorer::CanRestore(int conditionScore) const {
    if (conditionScore < kMinConditionScore || conditionScore > kMaxConditionScore) {
        throw InvalidConditionException("condition score must be in [0, 100]");
    }
    return conditionScore < kRestorableCondition;
}

void Restorer::CompleteTask() { ++completedTasks_; }

}  // namespace museum
