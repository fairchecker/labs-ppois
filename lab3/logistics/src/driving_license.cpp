#include "logistics/driving_license.hpp"

#include <algorithm>
#include <cmath>
#include <utility>

#include "logistics/driving_license.hpp"
#include "logistics/maintenance_record.hpp"
#include "logistics/fuel_record.hpp"
#include "logistics/vehicle.hpp"
#include "logistics/truck.hpp"
#include "logistics/van.hpp"
#include "logistics/refrigerated_truck.hpp"
#include "logistics/trailer.hpp"
#include "logistics/vehicle_fleet.hpp"
#include "logistics/exceptions.hpp"

namespace logistics {

DrivingLicense::DrivingLicense(std::string number, std::string category, int issuedDay,
                               int expiresDay)
    : number_(std::move(number)),
      category_(std::move(category)),
      issuedDay_(issuedDay),
      expiresDay_(expiresDay) {
    if (number_.empty() || category_.empty() || issuedDay_ < 0 || expiresDay_ <= issuedDay_) {
        throw InvalidLicenseException("Driving license requires a number, category and valid window");
    }
}

bool DrivingLicense::IsValidOn(int day) const {
    return day >= issuedDay_ && day <= expiresDay_;
}

bool DrivingLicense::AllowsCategory(const std::string& category) const {
    return category_ == category;
}

void DrivingLicense::Renew(int additionalDays) {
    if (additionalDays <= 0 || additionalDays > kMaxLicenseValidityDays) {
        throw InvalidLicenseException("License renewal period is out of range");
    }
    expiresDay_ += additionalDays;
}

int DrivingLicense::DaysUntilExpiry(int day) const {
    return std::max(0, expiresDay_ - day);
}

}  // namespace logistics
