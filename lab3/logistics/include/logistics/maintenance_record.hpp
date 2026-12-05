#pragma once

#include <memory>
#include <string>
#include <vector>

#include "logistics/constants.hpp"

/**
 * @file maintenance_record.hpp
 * @brief MaintenanceRecord declaration.
 */

namespace logistics {

/**
 * @class MaintenanceRecord
 * @brief Service visit with cost and odometer reading.
 */
class MaintenanceRecord {
    public:
    /**
     * @brief Creates a maintenance record.
     * @throws InvalidVehicleException when an identifier is empty or a value is negative.
     */
    MaintenanceRecord(std::string id, std::string vehicleId, int day, std::string kind, double cost,
                      double odometerKm, std::string notes);

    /// @brief Returns the record identifier.
    const std::string& Id() const { return id_; }

    /// @brief Returns the serviced vehicle identifier.
    const std::string& VehicleId() const { return vehicleId_; }

    /// @brief Returns the service day.
    int Day() const { return day_; }

    /// @brief Returns the service kind.
    const std::string& Kind() const { return kind_; }

    /// @brief Returns the service cost.
    double Cost() const { return cost_; }

    /// @brief Returns the odometer value at service time.
    double OdometerKm() const { return odometerKm_; }

    /// @brief Returns the free-form notes.
    const std::string& Notes() const { return notes_; }

    /**
     * @brief Checks whether the next service interval has elapsed.
     * @param currentOdometerKm current vehicle odometer.
     * @param intervalKm allowed interval between services.
     */
    bool IsOverdue(double currentOdometerKm, double intervalKm) const;

    /**
     * @brief Service cost per kilometre since the previous reading.
     * @param previousOdometerKm odometer before this service.
     */
    double CostPerKm(double previousOdometerKm) const;

    /// @brief Builds a one-line service description.
    std::string Describe() const;

    private:
    std::string id_;
    std::string vehicleId_;
    int day_;
    std::string kind_;
    double cost_;
    double odometerKm_;
    std::string notes_;
};

}  // namespace logistics
