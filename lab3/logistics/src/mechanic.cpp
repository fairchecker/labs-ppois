#include "logistics/mechanic.hpp"

#include <algorithm>
#include <utility>

#include "logistics/mechanic.hpp"
#include "logistics/person.hpp"
#include "logistics/employee.hpp"
#include "logistics/driver.hpp"
#include "logistics/dispatcher.hpp"
#include "logistics/logistics_manager.hpp"
#include "logistics/warehouse_manager.hpp"
#include "logistics/hr_manager.hpp"
#include "logistics/accountant.hpp"
#include "logistics/exceptions.hpp"

namespace logistics {

namespace {

constexpr int kMinCertificationLevel = 1;

constexpr int kMaxCertificationLevel = 3;

constexpr int kUniversalMechanicLevel = 3;

}  // namespace

Mechanic::Mechanic(std::string id, std::string fullName, std::string phone, std::string email,
                   std::string employeeId, int hiredYear, double monthlySalary,
                   std::string specialization, int certificationLevel)
    : Employee(std::move(id), std::move(fullName), std::move(phone), std::move(email),
               std::move(employeeId), hiredYear, monthlySalary, "workshop"),
      specialization_(std::move(specialization)),
      completedRepairs_(0),
      certificationLevel_(certificationLevel) {
    const bool levelValid =
        certificationLevel_ >= kMinCertificationLevel && certificationLevel_ <= kMaxCertificationLevel;
    if (specialization_.empty() || !levelValid) {
        throw InvalidClientException("Mechanic requires a specialization and valid level");
    }
}

bool Mechanic::CanRepair(const std::string& vehicleType) const {
    return certificationLevel_ >= kUniversalMechanicLevel || specialization_ == vehicleType;
}

void Mechanic::CompleteRepair() { ++completedRepairs_; }

}  // namespace logistics
