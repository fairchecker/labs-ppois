#pragma once

#include <string>
#include <vector>

#include "logistics/constants.hpp"

#include "logistics/employee.hpp"

/**
 * @file dispatcher.hpp
 * @brief Dispatcher declaration.
 */

namespace logistics {

/**
 * @class Dispatcher
 * @brief Assigns shipments to drivers and tracks their workload.
 */
class Dispatcher : public Employee {
    public:
    /**
     * @brief Creates a dispatcher.
     * @throws InvalidClientException when the shift is empty.
     */
    Dispatcher(std::string id, std::string fullName, std::string phone, std::string email,
               std::string employeeId, int hiredYear, double monthlySalary, std::string shift);

    /// @brief Returns the working shift.
    const std::string& Shift() const { return shift_; }

    /// @brief Returns the identifiers of assigned shipments.
    const std::vector<std::string>& AssignedShipmentIds() const { return assignedShipmentIds_; }

    /**
     * @brief Assigns a shipment to the dispatcher.
     * @throws InvalidShipmentException when the shipment is already assigned.
     */
    void AssignShipment(const std::string& shipmentId);

    /**
     * @brief Releases a shipment from the dispatcher.
     * @return true when the shipment was assigned.
     */
    bool ReleaseShipment(const std::string& shipmentId);

    /**
     * @brief Checks whether the workload exceeds a limit.
     * @param maxAssignments maximum concurrent shipments.
     */
    bool IsOverloaded(int maxAssignments) const;

    /// @brief Returns the current workload.
    std::size_t Workload() const { return assignedShipmentIds_.size(); }

    /// @brief Returns the role name.
    std::string Role() const override { return "dispatcher"; }

    private:
    std::string shift_;
    std::vector<std::string> assignedShipmentIds_;
};

}  // namespace logistics
