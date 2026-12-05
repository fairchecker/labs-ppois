#include "logistics/warehouse_manager.hpp"

#include <algorithm>
#include <utility>

#include "logistics/warehouse_manager.hpp"
#include "logistics/person.hpp"
#include "logistics/employee.hpp"
#include "logistics/driver.hpp"
#include "logistics/dispatcher.hpp"
#include "logistics/logistics_manager.hpp"
#include "logistics/mechanic.hpp"
#include "logistics/hr_manager.hpp"
#include "logistics/accountant.hpp"
#include "logistics/exceptions.hpp"

namespace logistics {

namespace {

constexpr double kDailyVolumeLimitM3 = 500.0;

}  // namespace

WarehouseManager::WarehouseManager(std::string id, std::string fullName, std::string phone,
                                   std::string email, std::string employeeId, int hiredYear,
                                   double monthlySalary, std::string warehouseId, std::string shift)
    : Employee(std::move(id), std::move(fullName), std::move(phone), std::move(email),
               std::move(employeeId), hiredYear, monthlySalary, "warehouse"),
      warehouseId_(std::move(warehouseId)),
      shift_(std::move(shift)),
      processedOperations_(0) {
    if (warehouseId_.empty() || shift_.empty()) {
        throw InvalidClientException("Warehouse manager requires a warehouse and shift");
    }
}

void WarehouseManager::RegisterOperation() { ++processedOperations_; }

bool WarehouseManager::CanHandle(double volumeM3) const {
    return volumeM3 > 0.0 && volumeM3 <= kDailyVolumeLimitM3;
}

}  // namespace logistics
