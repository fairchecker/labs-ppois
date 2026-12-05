#include "logistics/claim.hpp"

#include <algorithm>
#include <utility>

#include "logistics/claim.hpp"
#include "logistics/invoice.hpp"
#include "logistics/payment.hpp"
#include "logistics/tariff.hpp"
#include "logistics/pricing_engine.hpp"
#include "logistics/insurance_policy.hpp"
#include "logistics/company_finance.hpp"
#include "logistics/tax_calculator.hpp"
#include "logistics/salary.hpp"
#include "logistics/exceptions.hpp"

namespace logistics {

namespace {

constexpr int kFirstDay = 0;

}  // namespace

Claim::Claim(std::string id, std::string shipmentId, std::string reason, InsurancePolicy policy,
             double amount, int filedDay)
    : id_(std::move(id)),
      shipmentId_(std::move(shipmentId)),
      reason_(std::move(reason)),
      policy_(std::move(policy)),
      amount_(amount),
      status_(ClaimStatus::Open),
      filedDay_(filedDay) {
    if (id_.empty() || shipmentId_.empty() || reason_.empty() || amount_ <= 0.0 ||
        filedDay_ < kFirstDay) {
        throw InsuranceClaimException("Claim has an invalid identifier, reason, amount or day");
    }
}

void Claim::Approve() {
    if (!IsOpen()) {
        throw InsuranceClaimException("Only an open claim can be approved");
    }
    status_ = ClaimStatus::Approved;
}

void Claim::Reject() {
    if (!IsOpen()) {
        throw InsuranceClaimException("Only an open claim can be rejected");
    }
    status_ = ClaimStatus::Rejected;
}

std::string Claim::Describe() const {
    return "claim " + id_ + " for shipment " + shipmentId_ + ", amount " + std::to_string(amount_);
}

}  // namespace logistics
