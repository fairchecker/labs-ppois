#include "museum/exhibit.hpp"

#include <utility>

#include "museum/artifact.hpp"
#include "museum/constants.hpp"
#include "museum/exceptions.hpp"
#include "museum/fossil.hpp"
#include "museum/jewelry.hpp"
#include "museum/manuscript.hpp"
#include "museum/painting.hpp"
#include "museum/sculpture.hpp"
#include "museum/textile.hpp"
#include "museum/weapon.hpp"

namespace museum {

Exhibit::Exhibit(std::string id, std::string title, std::string epoch, int conditionScore,
                 double appraisedValue)
    : id_(std::move(id)),
      title_(std::move(title)),
      epoch_(std::move(epoch)),
      conditionScore_(conditionScore),
      appraisedValue_(appraisedValue) {
    if (id_.empty() || title_.empty()) {
        throw InvalidExhibitException("exhibit id and title must not be empty");
    }
    if (conditionScore_ < kMinConditionScore || conditionScore_ > kMaxConditionScore) {
        throw InvalidConditionException("condition score must be in [0, 100]");
    }
    if (appraisedValue_ < 0.0) {
        throw InvalidExhibitException("appraised value must not be negative");
    }
}

void Exhibit::AssessCondition(int score) {
    if (score < kMinConditionScore || score > kMaxConditionScore) {
        throw InvalidConditionException("condition score must be in [0, 100]");
    }
    conditionScore_ = score;
}

void Exhibit::Depreciate(double percent) {
    if (percent < kPercentMin || percent > kPercentMax) {
        throw InvalidExhibitException("depreciation percent must be in [0, 100]");
    }
    appraisedValue_ -= appraisedValue_ * percent / kPercentMax;
}

bool Exhibit::IsLoanable() const { return conditionScore_ >= kLoanableCondition; }

std::string Exhibit::Summary() const {
    return Category() + ": " + title_ + ", condition " + std::to_string(conditionScore_) +
           ", value " + std::to_string(appraisedValue_);
}

}  // namespace museum
