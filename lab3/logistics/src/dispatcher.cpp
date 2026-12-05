#include "logistics/dispatcher.hpp"

#include <algorithm>
#include <utility>

#include "logistics/dispatcher.hpp"
#include "logistics/person.hpp"
#include "logistics/employee.hpp"
#include "logistics/driver.hpp"
#include "logistics/logistics_manager.hpp"
#include "logistics/warehouse_manager.hpp"
#include "logistics/mechanic.hpp"
#include "logistics/hr_manager.hpp"
#include "logistics/accountant.hpp"
#include "logistics/exceptions.hpp"

namespace logistics {

Dispatcher::Dispatcher(std::string id, std::string fullName, std::string phone, std::string email,
                       std::string employeeId, int hiredYear, double monthlySalary,
                       std::string shift)
    : Employee(std::move(id), std::move(fullName), std::move(phone), std::move(email),
               std::move(employeeId), hiredYear, monthlySalary, "dispatch"),
      shift_(std::move(shift)) {
    if (shift_.empty()) {
        throw InvalidClientException("Dispatcher requires a working shift");
    }
}

void Dispatcher::AssignShipment(const std::string& shipmentId) {
    const auto found = std::find(assignedShipmentIds_.begin(), assignedShipmentIds_.end(), shipmentId);
    if (found != assignedShipmentIds_.end()) {
        throw InvalidShipmentException("Shipment is already assigned to the dispatcher");
    }
    assignedShipmentIds_.push_back(shipmentId);
}

bool Dispatcher::ReleaseShipment(const std::string& shipmentId) {
    const auto found = std::find(assignedShipmentIds_.begin(), assignedShipmentIds_.end(), shipmentId);
    if (found == assignedShipmentIds_.end()) {
        return false;
    }
    assignedShipmentIds_.erase(found);
    return true;
}

bool Dispatcher::IsOverloaded(int maxAssignments) const {
    return maxAssignments >= 0 && static_cast<int>(assignedShipmentIds_.size()) > maxAssignments;
}

}  // namespace logistics
