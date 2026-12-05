#include "museum/visitor_feedback.hpp"

#include <algorithm>
#include <utility>

#include "museum/access_card.hpp"
#include "museum/access_log.hpp"
#include "museum/alarm_system.hpp"
#include "museum/cafe.hpp"
#include "museum/climate_log.hpp"
#include "museum/constants.hpp"
#include "museum/exceptions.hpp"
#include "museum/feedback_board.hpp"
#include "museum/incident.hpp"
#include "museum/parking_lot.hpp"
#include "museum/security_camera.hpp"
#include "museum/security_system.hpp"
#include "museum/visitor.hpp"

namespace museum {

VisitorFeedback::VisitorFeedback(std::string visitorId, int rating, std::string comment, int day)
    : visitorId_(std::move(visitorId)), rating_(rating), comment_(std::move(comment)), day_(day) {
    if (visitorId_.empty()) {
        throw FeedbackException("feedback visitor id must not be empty");
    }
    if (rating_ < kMinRating || rating_ > kMaxRating) {
        throw InvalidRatingException("rating must be in [1, 5]");
    }
    if (day_ < 0) {
        throw FeedbackException("feedback day must not be negative");
    }
}

bool VisitorFeedback::IsPositive() const { return rating_ >= 4; }

bool VisitorFeedback::IsComplaint() const { return rating_ <= 2; }

bool VisitorFeedback::WrittenBy(const Visitor& visitor) const {
    return visitorId_ == visitor.Id();
}

}  // namespace museum
