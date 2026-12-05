#pragma once

#include <string>

#include "museum/museum_exception.hpp"

namespace museum {

/// Thrown when a security operation cannot be performed.
class SecurityException : public MuseumException {
    public:
    explicit SecurityException(const std::string& message);
};

}  // namespace museum
