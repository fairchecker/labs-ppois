#include "museum/feedback_board.hpp"

#include <algorithm>
#include <utility>

#include "museum/access_card.hpp"
#include "museum/access_log.hpp"
#include "museum/alarm_system.hpp"
#include "museum/cafe.hpp"
#include "museum/climate_log.hpp"
#include "museum/constants.hpp"
#include "museum/exceptions.hpp"
#include "museum/incident.hpp"
#include "museum/parking_lot.hpp"
#include "museum/security_camera.hpp"
#include "museum/security_system.hpp"
#include "museum/visitor.hpp"
#include "museum/visitor_feedback.hpp"

namespace museum {

FeedbackBoard::FeedbackBoard(int maxSize) : maxSize_(maxSize) {
    if (maxSize_ <= 0) {
        throw FeedbackException("feedback board capacity must be positive");
    }
}

bool FeedbackBoard::Add(const VisitorFeedback& feedback) {
    if (feedbacks_.size() >= static_cast<std::size_t>(maxSize_)) {
        throw FeedbackException("feedback board is full");
    }
    feedbacks_.push_back(feedback);
    return true;
}

double FeedbackBoard::AverageRating() const {
    if (feedbacks_.empty()) {
        throw FeedbackException("feedback board is empty");
    }
    double total = 0.0;
    for (const VisitorFeedback& feedback : feedbacks_) {
        total += static_cast<double>(feedback.Rating());
    }
    return total / static_cast<double>(feedbacks_.size());
}

std::size_t FeedbackBoard::ComplaintCount() const {
    return static_cast<std::size_t>(std::count_if(
        feedbacks_.begin(), feedbacks_.end(),
        [](const VisitorFeedback& feedback) { return feedback.IsComplaint(); }));
}

void FeedbackBoard::Clear() { feedbacks_.clear(); }

}  // namespace museum
