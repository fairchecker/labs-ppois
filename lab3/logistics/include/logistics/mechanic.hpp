#pragma once

#include <string>
#include <vector>

#include "logistics/constants.hpp"

#include "logistics/employee.hpp"

/**
 * @file mechanic.hpp
 * @brief Mechanic declaration.
 */

namespace logistics {

/**
 * @class Mechanic
 * @brief Performs vehicle maintenance and repairs.
 */
class Mechanic : public Employee {
    public:
    /**
     * @brief Creates a mechanic.
     * @throws InvalidClientException for an empty specialization or invalid level.
     */
    Mechanic(std::string id, std::string fullName, std::string phone, std::string email,
             std::string employeeId, int hiredYear, double monthlySalary,
             std::string specialization, int certificationLevel);

    /// @brief Returns the repair specialization.
    const std::string& Specialization() const { return specialization_; }

    /// @brief Returns the number of completed repairs.
    int CompletedRepairs() const { return completedRepairs_; }

    /// @brief Returns the certification level in [1, 3].
    int CertificationLevel() const { return certificationLevel_; }

    /**
     * @brief Checks whether the mechanic can repair a given vehicle type.
     * @param vehicleType vehicle type name.
     */
    bool CanRepair(const std::string& vehicleType) const;

    /// @brief Registers one completed repair.
    void CompleteRepair();

    /// @brief Returns the role name.
    std::string Role() const override { return "mechanic"; }

    private:
    std::string specialization_;
    int completedRepairs_;
    int certificationLevel_;
};

}  // namespace logistics
