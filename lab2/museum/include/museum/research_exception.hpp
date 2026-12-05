#pragma once

#include <string>

#include "museum/museum_exception.hpp"

namespace museum {

/// Thrown when a research workflow is violated.
class ResearchException : public MuseumException {
    public:
    explicit ResearchException(const std::string& message);
};

}  // namespace museum
