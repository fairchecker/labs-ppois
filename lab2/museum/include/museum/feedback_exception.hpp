#pragma once

#include <string>

#include "museum/museum_exception.hpp"

namespace museum {

/// Thrown when visitor feedback cannot be processed.
class FeedbackException : public MuseumException {
    public:
    explicit FeedbackException(const std::string& message);
};

}  // namespace museum
