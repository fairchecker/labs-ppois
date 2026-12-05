#pragma once

#include <string>
#include <vector>

#include "logistics/constants.hpp"

/**
 * @file warehouse_operation.hpp
 * @brief WarehouseOperation declaration.
 */

namespace logistics {

/// @brief Kind of a warehouse operation.
enum class WarehouseOperationKind { Inbound, Outbound, Transfer };

/**
 * @class WarehouseOperation
 * @brief Inbound, outbound or transfer movement of cargo.
 */
class WarehouseOperation {
    public:
    /**
     * @brief Creates a warehouse operation.
     * @throws InvalidShipmentException for empty identifiers or invalid units/day.
     */
    WarehouseOperation(std::string id, std::string warehouseId, WarehouseOperationKind kind,
                       std::string cargoId, int units, int day);

    /// @brief Returns the operation identifier.
    const std::string& Id() const { return id_; }

    /// @brief Returns the warehouse identifier.
    const std::string& WarehouseId() const { return warehouseId_; }

    /// @brief Returns the operation kind.
    WarehouseOperationKind Kind() const { return kind_; }

    /// @brief Returns the cargo identifier.
    const std::string& CargoId() const { return cargoId_; }

    /// @brief Returns the moved unit count.
    int Units() const { return units_; }

    /// @brief Returns the operation day.
    int Day() const { return day_; }

    /// @brief Checks whether cargo enters the warehouse.
    bool IsInbound() const;

    /// @brief Checks whether cargo leaves the warehouse.
    bool IsOutbound() const;

    /// @brief Builds a one-line operation description.
    std::string Describe() const;

    private:
    std::string id_;
    std::string warehouseId_;
    WarehouseOperationKind kind_;
    std::string cargoId_;
    int units_;
    int day_;
};

}  // namespace logistics
