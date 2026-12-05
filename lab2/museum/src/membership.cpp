#include "museum/membership.hpp"

#include <utility>

#include "museum/visitor.hpp"
#include "museum/exceptions.hpp"

namespace museum {

Membership::Membership(std::string visitorId, int level, int validUntilDay)
    : visitorId_(std::move(visitorId)), level_(level), validUntilDay_(validUntilDay) {
    if (visitorId_.empty()) {
        throw InvalidMembershipException("membership visitor id must not be empty");
    }
    if (level_ < 1 || level_ > 3) {
        throw InvalidMembershipException("membership level must be in [1, 3]");
    }
    if (validUntilDay_ < 0) {
        throw InvalidMembershipException("membership validity day must not be negative");
    }
}

bool Membership::IsActive(int day) const { return day <= validUntilDay_; }

double Membership::DiscountPercent() const {
    if (level_ == 1) {
        return kBasicMembershipDiscount;
    }
    if (level_ == 2) {
        return kGoldMembershipDiscount;
    }
    return kPlatinumMembershipDiscount;
}

void Membership::Extend(int days) {
    if (days <= 0) {
        throw InvalidMembershipException("extension must be positive");
    }
    validUntilDay_ += days;
}

bool Membership::BelongsTo(const Visitor& visitor) const { return visitorId_ == visitor.Id(); }

}  // namespace museum
