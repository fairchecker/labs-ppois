#include "logistics/customer_feedback.hpp"

#include <utility>

#include "logistics/customer_feedback.hpp"
#include "logistics/client.hpp"
#include "logistics/loyalty_program.hpp"
#include "logistics/exceptions.hpp"

namespace logistics {

namespace {

constexpr double kMaxRating = 5.0;

}  // namespace

CustomerFeedback::CustomerFeedback(std::string id, std::string clientId, std::string orderId,
                                   double rating, std::string comment)
    : id_(std::move(id)),
      clientId_(std::move(clientId)),
      orderId_(std::move(orderId)),
      rating_(rating),
      comment_(std::move(comment)) {
    if (id_.empty() || clientId_.empty() || orderId_.empty() || rating_ < 0.0 ||
        rating_ > kMaxRating) {
        throw InvalidClientException("Feedback has an invalid identifier or rating");
    }
}

bool CustomerFeedback::IsPositive() const { return rating_ >= kPositiveFeedbackRating; }

bool CustomerFeedback::IsComplaint() const { return rating_ <= kComplaintRating; }

std::string CustomerFeedback::Summary() const {
    return std::to_string(rating_) + "/5: " + comment_;
}

}  // namespace logistics
