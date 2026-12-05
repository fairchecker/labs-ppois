#pragma once

#include <string>

#include "museum/museum_exception.hpp"

namespace museum {

/// Thrown when a rating is outside the supported range.
class InvalidRatingException : public MuseumException {
    public:
    explicit InvalidRatingException(const std::string& message);
};

}  // namespace museum
