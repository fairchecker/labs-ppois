#pragma once

#include <string>

#include "logistics/constants.hpp"

/**
 * @file loyalty_program.hpp
 * @brief LoyaltyProgram declaration.
 */

namespace logistics {

/**
 * @class LoyaltyProgram
 * @brief Accrues points and grants tier-based discounts.
 */
class LoyaltyProgram {
    public:
    /**
     * @brief Creates a loyalty account.
     * @throws InvalidClientException for an empty client identifier or invalid tier.
     */
    LoyaltyProgram(std::string clientId, int tier);

    /// @brief Returns the client identifier.
    const std::string& ClientId() const { return clientId_; }

    /// @brief Returns the current points.
    int Points() const { return points_; }

    /// @brief Returns the loyalty tier.
    int Tier() const { return tier_; }

    /**
     * @brief Accrues points for a payment.
     * @param amount paid amount.
     * @throws InvalidClientException when the amount is negative.
     */
    void AddPoints(double amount);

    /**
     * @brief Redeems points.
     * @throws InvalidClientException when there are not enough points.
     */
    void Redeem(int points);

    /// @brief Returns the discount percentage for the current tier.
    double DiscountPercent() const;

    /// @brief Upgrades the tier when enough points have been collected.
    void UpgradeTier();

    private:
    std::string clientId_;
    int points_;
    int tier_;
};

}  // namespace logistics
