#include "museum/condition_report.hpp"

#include <algorithm>
#include <utility>

#include "museum/book.hpp"
#include "museum/constants.hpp"
#include "museum/exceptions.hpp"
#include "museum/exhibit.hpp"
#include "museum/library.hpp"
#include "museum/publication.hpp"
#include "museum/research_project.hpp"
#include "museum/researcher.hpp"
#include "museum/restoration_lab.hpp"

namespace museum {

ConditionReport::ConditionReport(std::string exhibitId, int score, std::string notes, int day)
    : exhibitId_(std::move(exhibitId)), score_(score), notes_(std::move(notes)), day_(day) {
    if (exhibitId_.empty()) {
        throw InvalidExhibitException("condition report exhibit id must not be empty");
    }
    if (score_ < kMinConditionScore || score_ > kMaxConditionScore) {
        throw InvalidConditionException("condition score must be in [0, 100]");
    }
    if (day_ < 0) {
        throw InvalidExhibitException("condition report day must not be negative");
    }
}

bool ConditionReport::IsCritical() const { return score_ < kRestorableCondition; }

std::string ConditionReport::Recommendation() const {
    if (IsCritical()) {
        return "immediate restoration";
    }
    if (score_ < kLoanableCondition) {
        return "monitor condition";
    }
    return "stable";
}

bool ConditionReport::Concerns(const Exhibit& exhibit) const {
    return exhibitId_ == exhibit.Id();
}

}  // namespace museum
