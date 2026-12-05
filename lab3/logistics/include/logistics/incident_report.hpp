#pragma once

#include <string>
#include <vector>

#include "logistics/constants.hpp"

/**
 * @file incident_report.hpp
 * @brief IncidentReport declaration.
 */

namespace logistics {

/// @brief Severity of a transport incident.
enum class IncidentSeverity { Low, Medium, High, Critical };

/**
 * @class IncidentReport
 * @brief Operational incident linked to a shipment.
 */
class IncidentReport {
    public:
    /**
     * @brief Creates an unresolved incident.
     * @throws InvalidShipmentException for empty identifiers, invalid day or severity.
     */
    IncidentReport(std::string id, std::string shipmentId, std::string kind, IncidentSeverity severity,
                   int day);

    /// @brief Returns the incident identifier.
    const std::string& Id() const { return id_; }

    /// @brief Returns the shipment identifier.
    const std::string& ShipmentId() const { return shipmentId_; }

    /// @brief Returns the incident kind.
    const std::string& Kind() const { return kind_; }

    /// @brief Returns the severity.
    IncidentSeverity Severity() const { return severity_; }

    /// @brief Returns the report day.
    int Day() const { return day_; }

    /// @brief Checks whether the incident is resolved.
    bool IsResolved() const { return resolved_; }

    /**
     * @brief Raises the severity by one level.
     * @throws InvalidShipmentException when the incident is already critical.
     */
    void Escalate();

    /**
     * @brief Marks the incident as resolved.
     * @throws InvalidShipmentException when it is already resolved.
     */
    void Resolve();

    /// @brief Checks whether the incident is critical.
    bool IsCritical() const { return severity_ == IncidentSeverity::Critical; }

    /// @brief Builds a one-line incident summary.
    std::string Describe() const;

    private:
    std::string id_;
    std::string shipmentId_;
    std::string kind_;
    IncidentSeverity severity_;
    int day_;
    bool resolved_;
};

}  // namespace logistics
