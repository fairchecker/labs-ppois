#pragma once

#include <memory>
#include <string>
#include <vector>

#include "logistics/constants.hpp"

/**
 * @file shipment.hpp
 * @brief Shipment declaration.
 */

namespace logistics {

/// @brief Lifecycle state of a shipment.
enum class ShipmentStatus { Planned, InTransit, Delivered, Delayed };

/**
 * @class Shipment
 * @brief Physical movement of an order by a vehicle and driver.
 */
class Shipment {
    public:
    /**
     * @brief Creates a planned shipment.
     * @throws InvalidShipmentException for empty identifiers or negative days.
     */
    Shipment(std::string id, std::string orderId, std::string vehicleId, std::string driverId,
             std::string routeId);

    /// @brief Returns the shipment identifier.
    const std::string& Id() const { return id_; }

    /// @brief Returns the order identifier.
    const std::string& OrderId() const { return orderId_; }

    /// @brief Returns the assigned vehicle identifier.
    const std::string& VehicleId() const { return vehicleId_; }

    /// @brief Returns the assigned driver identifier.
    const std::string& DriverId() const { return driverId_; }

    /// @brief Returns the route identifier.
    const std::string& RouteId() const { return routeId_; }

    /// @brief Returns the departure day.
    int DepartureDay() const { return departureDay_; }

    /// @brief Returns the arrival day.
    int ArrivalDay() const { return arrivalDay_; }

    /// @brief Returns the shipment status.
    ShipmentStatus Status() const { return status_; }

    /**
     * @brief Starts the shipment.
     * @param day departure day.
     * @throws InvalidShipmentException when the shipment is not planned.
     */
    void Depart(int day);

    /**
     * @brief Completes the shipment.
     * @param day arrival day.
     * @throws InvalidShipmentException when the shipment is not in transit or the day is invalid.
     */
    void Arrive(int day);

    /**
     * @brief Marks an in-transit shipment as delayed.
     * @throws InvalidShipmentException when the shipment is not in transit.
     */
    void MarkDelayed();

    /**
     * @brief Replaces the vehicle before departure.
     * @throws InvalidShipmentException when the shipment has already departed.
     */
    void ReassignVehicle(const std::string& vehicleId);

    /// @brief Checks whether the shipment has been delivered.
    bool IsDelivered() const { return status_ == ShipmentStatus::Delivered; }

    /**
     * @brief Days spent or planned in transit.
     * @param currentDay current calendar day, used before arrival.
     */
    int TransitDays(int currentDay) const;

    /// @brief Builds a one-line shipment summary.
    std::string Describe() const;

    private:
    std::string id_;
    std::string orderId_;
    std::string vehicleId_;
    std::string driverId_;
    std::string routeId_;
    int departureDay_;
    int arrivalDay_;
    ShipmentStatus status_;
};

}  // namespace logistics
