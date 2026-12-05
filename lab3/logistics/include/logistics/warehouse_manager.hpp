#pragma once

#include <string>
#include <vector>

#include "logistics/constants.hpp"

#include "logistics/employee.hpp"

/**
 * @file warehouse_manager.hpp
 * @brief WarehouseManager declaration.
 */

namespace logistics {

/**
 * @class WarehouseManager
 * @brief Supervises warehouse operations on a shift.
 */
class WarehouseManager : public Employee {
    public:
    /**
     * @brief Creates a warehouse manager.
     * @throws InvalidClientException when the warehouse identifier or shift is empty.
     */
    WarehouseManager(std::string id, std::string fullName, std::string phone, std::string email,
                     std::string employeeId, int hiredYear, double monthlySalary,
                     std::string warehouseId, std::string shift);

    /// @brief Returns the managed warehouse identifier.
    const std::string& WarehouseId() const { return warehouseId_; }

    /// @brief Returns the working shift.
    const std::string& Shift() const { return shift_; }

    /// @brief Returns the number of processed operations.
    int ProcessedOperations() const { return processedOperations_; }

    /// @brief Registers one processed warehouse operation.
    void RegisterOperation();

    /**
     * @brief Checks whether the daily volume limit allows an operation.
     * @param volumeM3 requested volume.
     */
    bool CanHandle(double volumeM3) const;

    /// @brief Returns the role name.
    std::string Role() const override { return "warehouse manager"; }

    private:
    std::string warehouseId_;
    std::string shift_;
    int processedOperations_;
};

}  // namespace logistics
