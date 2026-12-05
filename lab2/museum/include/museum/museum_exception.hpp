#pragma once

#include <stdexcept>
#include <string>

namespace museum {

/// Base class for every museum-specific error.
class MuseumException : public std::runtime_error {
    public:
    explicit MuseumException(const std::string& message);
};

}  // namespace museum
