#pragma once

#include <string>
#include <vector>

#include "logistics/constants.hpp"

#include "logistics/driving_license.hpp"
#include "logistics/employee.hpp"

/**
 * @file driver.hpp
 * @brief Driver declaration.
 */

namespace logistics {

/// @brief Employee availability during a trip.
enum class DriverStatus { Available, OnTrip, OffDuty };

/**
 * @class Driver
 * @brief Employee who operates vehicles and holds a driving license.
 */
class Driver : public Employee {
    public:
    /**
     * @brief Creates a driver.
     * @throws InvalidClientException for invalid experience or rating.
     */
    Driver(std::string id, std::string fullName, std::string phone, std::string email,
           std::string employeeId, int hiredYear, double monthlySalary, DrivingLicense license,
           int experienceYears, double rating);

    /// @brief Returns the driving license.
    const DrivingLicense& License() const { return license_; }

    /// @brief Returns the driving experience in years.
    int ExperienceYears() const { return experienceYears_; }

    /// @brief Returns the customer rating in [0, 5].
    double Rating() const { return rating_; }

    /// @brief Returns the current assignment status.
    DriverStatus Status() const { return status_; }

    /**
     * @brief Checks whether the driver may operate a vehicle category now.
     * @param category required driving license category.
     */
    bool CanDrive(const std::string& category) const;

    /**
     * @brief Marks the driver as assigned to a trip.
     * @throws DriverNotAvailableException when the driver is not available.
     */
    void BeginTrip();

    /// @brief Marks the driver as available again.
    void EndTrip();

    /**
     * @brief Updates the customer rating with a new score.
     * @param rating new rating in [0, 5].
     * @throws InvalidClientException when the rating is out of range.
     */
    void UpdateRating(double rating);

    /// @brief Returns the role name.
    std::string Role() const override { return "driver"; }

    private:
    DrivingLicense license_;
    int experienceYears_;
    double rating_;
    DriverStatus status_;
};

}  // namespace logistics
