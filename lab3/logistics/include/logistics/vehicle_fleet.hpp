#pragma once

#include <memory>
#include <string>
#include <vector>

#include "logistics/constants.hpp"

#include "logistics/fuel_record.hpp"
#include "logistics/maintenance_record.hpp"
#include "logistics/vehicle.hpp"

/**
 * @file vehicle_fleet.hpp
 * @brief VehicleFleet declaration.
 */

namespace logistics {

/**
 * @class VehicleFleet
 * @brief Owns vehicles and their service history.
 */
class VehicleFleet {
    public:
    /// @brief Creates an empty fleet.
    VehicleFleet() = default;

    /// @brief Fleets own vehicles and cannot be copied.
    VehicleFleet(const VehicleFleet&) = delete;
    /// @brief Fleets own vehicles and cannot be copy-assigned.
    VehicleFleet& operator=(const VehicleFleet&) = delete;
    /// @brief Moving a fleet transfers vehicle ownership.
    VehicleFleet(VehicleFleet&&) noexcept = default;
    /// @brief Moving a fleet transfers vehicle ownership.
    VehicleFleet& operator=(VehicleFleet&&) noexcept = default;

    /// @brief Returns the registered vehicles.
    const std::vector<std::unique_ptr<Vehicle>>& Vehicles() const { return vehicles_; }

    /// @brief Returns the maintenance history.
    const std::vector<MaintenanceRecord>& MaintenanceRecords() const { return maintenanceRecords_; }

    /// @brief Returns the fuel history.
    const std::vector<FuelRecord>& FuelRecords() const { return fuelRecords_; }

    /**
     * @brief Registers a vehicle.
     * @throws InvalidVehicleException when the pointer is null or the identifier is duplicated.
     */
    void AddVehicle(std::unique_ptr<Vehicle> vehicle);

    /**
     * @brief Finds a vehicle by identifier.
     * @return pointer to the vehicle, or nullptr.
     */
    Vehicle* FindVehicle(const std::string& vehicleId);

    /**
     * @brief Finds a vehicle by identifier in a const fleet.
     * @return pointer to the vehicle, or nullptr.
     */
    const Vehicle* FindVehicle(const std::string& vehicleId) const;

    /// @brief Returns pointers to all available vehicles.
    std::vector<Vehicle*> AvailableVehicles();

    /**
     * @brief Removes a vehicle from the fleet.
     * @return true when the vehicle was present.
     */
    bool RemoveVehicle(const std::string& vehicleId);

    /// @brief Returns the total payload capacity.
    double TotalCapacityKg() const;

    /// @brief Returns the percentage of available vehicles.
    double AvailabilityPercent() const;

    /**
     * @brief Records maintenance and sends the vehicle to the workshop.
     * @throws InvalidVehicleException when the vehicle does not exist or is unavailable.
     */
    void ScheduleMaintenance(const MaintenanceRecord& record);

    /**
     * @brief Records a refuelling event.
     * @throws InvalidVehicleException when the vehicle does not exist.
     */
    void RecordFuel(const FuelRecord& record);

    /// @brief Returns the number of registered vehicles.
    std::size_t VehicleCount() const { return vehicles_.size(); }

    private:
    std::vector<std::unique_ptr<Vehicle>> vehicles_;
    std::vector<MaintenanceRecord> maintenanceRecords_;
    std::vector<FuelRecord> fuelRecords_;
};

}  // namespace logistics
