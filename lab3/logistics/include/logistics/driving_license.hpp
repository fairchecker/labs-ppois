#pragma once

#include <memory>
#include <string>
#include <vector>

#include "logistics/constants.hpp"

/**
 * @file driving_license.hpp
 * @brief DrivingLicense declaration.
 */

namespace logistics {

/**
 * @class DrivingLicense
 * @brief License with category and validity window.
 */
class DrivingLicense {
    public:
    /**
     * @brief Creates a license.
     * @throws InvalidLicenseException for an empty number or category, or an invalid window.
     */
    DrivingLicense(std::string number, std::string category, int issuedDay, int expiresDay);

    /// @brief Returns the license number.
    const std::string& Number() const { return number_; }

    /// @brief Returns the license category.
    const std::string& Category() const { return category_; }

    /// @brief Returns the issue day.
    int IssuedDay() const { return issuedDay_; }

    /// @brief Returns the expiry day.
    int ExpiresDay() const { return expiresDay_; }

    /**
     * @brief Checks whether the license is valid on a day.
     * @param day calendar day.
     */
    bool IsValidOn(int day) const;

    /**
     * @brief Checks whether the license covers a vehicle category.
     * @param category required category.
     */
    bool AllowsCategory(const std::string& category) const;

    /**
     * @brief Extends the license.
     * @param additionalDays extension in (0, kMaxLicenseValidityDays].
     * @throws InvalidLicenseException when the extension is out of range.
     */
    void Renew(int additionalDays);

    /**
     * @brief Days left before expiry.
     * @param day current calendar day.
     * @return remaining days, zero when already expired.
     */
    int DaysUntilExpiry(int day) const;

    private:
    std::string number_;
    std::string category_;
    int issuedDay_;
    int expiresDay_;
};

}  // namespace logistics
