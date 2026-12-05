#pragma once

#include <string>
#include <vector>

#include "logistics/constants.hpp"

#include "logistics/insurance_policy.hpp"

/**
 * @file claim.hpp
 * @brief Claim declaration.
 */

namespace logistics {

/// @brief Resolution state of an insurance claim.
enum class ClaimStatus { Open, Approved, Rejected };

/**
 * @class Claim
 * @brief Insurance claim raised for a shipment.
 */
class Claim {
    public:
    /**
     * @brief Creates an open claim.
     * @throws InsuranceClaimException for empty identifiers or invalid amount/day.
     */
    Claim(std::string id, std::string shipmentId, std::string reason, InsurancePolicy policy,
          double amount, int filedDay);

    /// @brief Returns the claim identifier.
    const std::string& Id() const { return id_; }

    /// @brief Returns the shipment identifier.
    const std::string& ShipmentId() const { return shipmentId_; }

    /// @brief Returns the claim reason.
    const std::string& Reason() const { return reason_; }

    /// @brief Returns the insurance policy backing the claim.
    const InsurancePolicy& Policy() const { return policy_; }

    /// @brief Checks whether the policy covers the claimed amount.
    bool IsCoveredByPolicy() const { return policy_.Covers(amount_); }

    /// @brief Returns the claimed amount.
    double Amount() const { return amount_; }

    /// @brief Returns the claim status.
    ClaimStatus Status() const { return status_; }

    /// @brief Returns the filing day.
    int FiledDay() const { return filedDay_; }

    /// @brief Approves an open claim.
    void Approve();

    /// @brief Rejects an open claim.
    void Reject();

    /// @brief Checks whether the claim is still open.
    bool IsOpen() const { return status_ == ClaimStatus::Open; }

    /// @brief Builds a one-line claim summary.
    std::string Describe() const;

    private:
    std::string id_;
    std::string shipmentId_;
    std::string reason_;
    InsurancePolicy policy_;
    double amount_;
    ClaimStatus status_;
    int filedDay_;
};

}  // namespace logistics
