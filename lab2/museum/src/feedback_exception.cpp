#include "museum/feedback_exception.hpp"

namespace museum {

FeedbackException::FeedbackException(const std::string& message) : MuseumException(message) {}

}  // namespace museum
