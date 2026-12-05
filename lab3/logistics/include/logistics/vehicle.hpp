#pragma once

#include <memory>
#include <string>
#include <vector>

#include "logistics/constants.hpp"

/**
 * @file vehicle.hpp
 * @brief Vehicle declaration.
 */

namespace logistics {

/// @brief Operational state of a vehicle.
enum class VehicleStatus { Available, OnRoute, Maintenance, Retired };

/**
 * @class Vehicle
 * @brief Abstract transport unit with capacity, fuel and status.
 */
class Vehicle {
    public:
    /**
     * @brief Creates a vehicle in the available state.
     * @throws InvalidVehicleException for an empty identifier, plate or invalid measures.
     */
    Vehicle(std::string id, std::string plateNumber, double capacityKg, double capacityVolumeM3,
            double odometerKm, double fuelLiters);

    /// @brief Virtual destructor for polymorphic fleets.
    virtual ~Vehicle() = default;

    /// @brief Returns the vehicle identifier.
    const std::string& Id() const { return id_; }

    /// @brief Returns the plate number.
    const std::string& PlateNumber() const { return plateNumber_; }

    /// @brief Returns the payload limit in kilograms.
    double CapacityKg() const { return capacityKg_; }

    /// @brief Returns the volume limit in cubic metres.
    double CapacityVolumeM3() const { return capacityVolumeM3_; }

    /// @brief Returns the odometer in kilometres.
    double OdometerKm() const { return odometerKm_; }

    /// @brief Returns the current fuel volume in litres.
    double FuelLiters() const { return fuelLiters_; }

    /// @brief Returns the operational status.
    VehicleStatus Status() const { return status_; }

    /**
     * @brief Checks whether the vehicle can carry a load.
     * @param weightKg cargo weight.
     * @param volumeM3 cargo volume.
     */
    bool CanCarry(double weightKg, double volumeM3) const;

    /**
     * @brief Validates a load against the vehicle limits.
     * @throws InvalidVehicleException when a measure is negative.
     * @throws VehicleOverloadException when weight or volume exceeds the capacity.
     */
    void ValidateLoad(double weightKg, double volumeM3) const;

    /**
     * @brief Ratio of a load to the payload limit.
     * @param weightKg cargo weight.
     * @return percentage in [0, 100] for a valid load.
     */
    double UtilizationPercent(double weightKg) const;

    /**
     * @brief Adds fuel to the tank.
     * @param liters volume to add.
     * @param tankCapacityLiters tank capacity.
     * @throws InvalidVehicleException when the volume is invalid or overflows the tank.
     */
    void Refuel(double liters, double tankCapacityLiters);

    /**
     * @brief Drives a distance and consumes fuel.
     * @param distanceKm distance in kilometres.
     * @throws InvalidVehicleException when the vehicle is unavailable or out of fuel.
     */
    void Drive(double distanceKm);

    /**
     * @brief Sends an available vehicle to maintenance.
     * @throws VehicleNotAvailableException when the vehicle is not available.
     */
    void SendToMaintenance();

    /**
     * @brief Returns a serviced vehicle to service.
     * @throws VehicleNotAvailableException when the vehicle is not in maintenance.
     */
    void ReturnToService();

    /**
     * @brief Marks an available vehicle as travelling.
     * @throws VehicleNotAvailableException when the vehicle is not available.
     */
    void MarkOnRoute();

    /**
     * @brief Marks a travelling vehicle as available.
     * @throws VehicleNotAvailableException when the vehicle is not on a route.
     */
    void CompleteRoute();

    /**
     * @brief Retires a vehicle from active service.
     * @throws VehicleNotAvailableException when the vehicle is on a route.
     */
    void Retire();

    /// @brief Checks whether the vehicle is available.
    bool IsAvailable() const { return status_ == VehicleStatus::Available; }

    /// @brief Returns the remaining range in kilometres.
    double RangeKm() const;

    /// @brief Returns the vehicle type name.
    virtual std::string TypeName() const = 0;

    /// @brief Returns fuel consumption per 100 km.
    virtual double FuelPer100Km() const = 0;

    protected:
    std::string id_;
    std::string plateNumber_;
    double capacityKg_;
    double capacityVolumeM3_;
    double odometerKm_;
    double fuelLiters_;
    VehicleStatus status_;
};

}  // namespace logistics
