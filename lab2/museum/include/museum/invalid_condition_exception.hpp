#pragma once

#include <string>

#include "museum/museum_exception.hpp"

namespace museum {

/// Thrown when a condition score is outside the supported range.
class InvalidConditionException : public MuseumException {
    public:
    explicit InvalidConditionException(const std::string& message);
};

}  // namespace museum
