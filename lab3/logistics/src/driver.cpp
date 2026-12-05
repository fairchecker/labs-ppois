#include "logistics/driver.hpp"

#include <algorithm>
#include <utility>

#include "logistics/driver.hpp"
#include "logistics/person.hpp"
#include "logistics/employee.hpp"
#include "logistics/dispatcher.hpp"
#include "logistics/logistics_manager.hpp"
#include "logistics/warehouse_manager.hpp"
#include "logistics/mechanic.hpp"
#include "logistics/hr_manager.hpp"
#include "logistics/accountant.hpp"
#include "logistics/exceptions.hpp"

namespace logistics {

namespace {

constexpr int kMaxDrivingExperienceYears = 60;

constexpr double kMaxRating = 5.0;

}  // namespace

Driver::Driver(std::string id, std::string fullName, std::string phone, std::string email,
               std::string employeeId, int hiredYear, double monthlySalary, DrivingLicense license,
               int experienceYears, double rating)
    : Employee(std::move(id), std::move(fullName), std::move(phone), std::move(email),
               std::move(employeeId), hiredYear, monthlySalary, "transport"),
      license_(std::move(license)),
      experienceYears_(experienceYears),
      rating_(rating),
      status_(DriverStatus::Available) {
    if (experienceYears_ < 0 || experienceYears_ > kMaxDrivingExperienceYears ||
        rating_ < 0.0 || rating_ > kMaxRating) {
        throw InvalidClientException("Driver experience or rating is out of range");
    }
}

bool Driver::CanDrive(const std::string& category) const {
    return status_ == DriverStatus::Available && license_.AllowsCategory(category);
}

void Driver::BeginTrip() {
    if (status_ != DriverStatus::Available) {
        throw DriverNotAvailableException("Driver is not available for a trip");
    }
    status_ = DriverStatus::OnTrip;
}

void Driver::EndTrip() {
    if (status_ != DriverStatus::OnTrip) {
        throw DriverNotAvailableException("Driver is not currently on a trip");
    }
    status_ = DriverStatus::Available;
}

void Driver::UpdateRating(double rating) {
    if (rating < 0.0 || rating > kMaxRating) {
        throw InvalidClientException("Driver rating is out of range");
    }
    rating_ = rating;
}

}  // namespace logistics
