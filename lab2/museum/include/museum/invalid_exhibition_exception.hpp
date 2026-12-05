#pragma once

#include <string>

#include "museum/museum_exception.hpp"

namespace museum {

/// Thrown when an exhibition record is malformed.
class InvalidExhibitionException : public MuseumException {
    public:
    explicit InvalidExhibitionException(const std::string& message);
};

}  // namespace museum
