#pragma once

#include <string>

#include "museum/museum_exception.hpp"

namespace museum {

/// Thrown when a person record is malformed.
class InvalidPersonException : public MuseumException {
    public:
    explicit InvalidPersonException(const std::string& message);
};

}  // namespace museum
