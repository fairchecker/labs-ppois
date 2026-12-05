#pragma once

#include <string>

#include "museum/museum_exception.hpp"

namespace museum {

/// Thrown when an exhibit record is malformed.
class InvalidExhibitException : public MuseumException {
    public:
    explicit InvalidExhibitException(const std::string& message);
};

}  // namespace museum
