#include "logistics/loyalty_program.hpp"

#include <utility>

#include "logistics/loyalty_program.hpp"
#include "logistics/client.hpp"
#include "logistics/customer_feedback.hpp"
#include "logistics/exceptions.hpp"

namespace logistics {

namespace {

constexpr double kTierDiscountPercent = 5.0;

constexpr int kPointsPerTier = 100;

constexpr int kMinLoyaltyTier = 1;

}  // namespace

LoyaltyProgram::LoyaltyProgram(std::string clientId, int tier)
    : clientId_(std::move(clientId)), points_(0), tier_(tier) {
    if (clientId_.empty() || tier_ < kMinLoyaltyTier || tier_ > kMaxLoyaltyTier) {
        throw InvalidClientException("Loyalty account requires a client and a valid tier");
    }
}

void LoyaltyProgram::AddPoints(double amount) {
    if (amount < 0.0) {
        throw InvalidClientException("Loyalty purchase amount cannot be negative");
    }
    const int earned = static_cast<int>(amount * kLoyaltyPointsPerCurrency);
    points_ += earned;
}

void LoyaltyProgram::Redeem(int points) {
    if (points <= 0 || points > points_) {
        throw InvalidClientException("Loyalty redemption exceeds the available points");
    }
    points_ -= points;
}

double LoyaltyProgram::DiscountPercent() const {
    return static_cast<double>(tier_) * kTierDiscountPercent;
}

void LoyaltyProgram::UpgradeTier() {
    const int eligibleTier = (points_ / kPointsPerTier) + kMinLoyaltyTier;
    tier_ = eligibleTier < kMaxLoyaltyTier ? eligibleTier : kMaxLoyaltyTier;
}

}  // namespace logistics
