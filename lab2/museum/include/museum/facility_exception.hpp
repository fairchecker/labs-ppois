#pragma once

#include <string>

#include "museum/museum_exception.hpp"

namespace museum {

/// Thrown when a museum facility operation is invalid.
class FacilityException : public MuseumException {
    public:
    explicit FacilityException(const std::string& message);
};

}  // namespace museum
