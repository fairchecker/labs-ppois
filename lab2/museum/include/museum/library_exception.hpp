#pragma once

#include <string>

#include "museum/museum_exception.hpp"

namespace museum {

/// Thrown when a library operation cannot be completed.
class LibraryException : public MuseumException {
    public:
    explicit LibraryException(const std::string& message);
};

}  // namespace museum
