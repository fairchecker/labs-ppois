#pragma once

#include <string>

#include "museum/museum_exception.hpp"

namespace museum {

/// Thrown when a restoration workflow is violated.
class RestorationException : public MuseumException {
    public:
    explicit RestorationException(const std::string& message);
};

}  // namespace museum
