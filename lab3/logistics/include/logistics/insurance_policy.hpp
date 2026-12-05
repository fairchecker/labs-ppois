#pragma once

#include <string>
#include <vector>

#include "logistics/constants.hpp"

/**
 * @file insurance_policy.hpp
 * @brief InsurancePolicy declaration.
 */

namespace logistics {

/**
 * @class InsurancePolicy
 * @brief Vehicle insurance with premium and coverage.
 */
class InsurancePolicy {
    public:
    /**
     * @brief Creates a policy.
     * @throws InsuranceClaimException for an empty identifier/provider or invalid values.
     */
    InsurancePolicy(std::string id, std::string vehicleId, std::string provider,
                    double monthlyPremium, double coverageAmount, int validUntilDay);

    /// @brief Returns the policy identifier.
    const std::string& Id() const { return id_; }

    /// @brief Returns the insured vehicle identifier.
    const std::string& VehicleId() const { return vehicleId_; }

    /// @brief Returns the insurance provider.
    const std::string& Provider() const { return provider_; }

    /// @brief Returns the monthly premium.
    double MonthlyPremium() const { return monthlyPremium_; }

    /// @brief Returns the coverage amount.
    double CoverageAmount() const { return coverageAmount_; }

    /// @brief Returns the last covered day.
    int ValidUntilDay() const { return validUntilDay_; }

    /**
     * @brief Premium for a number of months.
     * @throws InsuranceClaimException when the period is not positive.
     */
    double PremiumFor(int months) const;

    /**
     * @brief Checks whether an amount is covered.
     * @param amount claimed amount.
     */
    bool Covers(double amount) const;

    /**
     * @brief Checks whether the policy is valid on a day.
     * @param day calendar day.
     */
    bool IsValidOn(int day) const;

    /**
     * @brief Ratio of a claim to the coverage amount.
     * @throws InsuranceClaimException when the claim exceeds the coverage.
     */
    double ClaimRatio(double amount) const;

    private:
    std::string id_;
    std::string vehicleId_;
    std::string provider_;
    double monthlyPremium_;
    double coverageAmount_;
    int validUntilDay_;
};

}  // namespace logistics
