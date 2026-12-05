#pragma once

#include <string>

#include "museum/museum_exception.hpp"

namespace museum {

/// Thrown when an exhibit cannot be found in its container.
class ExhibitNotFoundException : public MuseumException {
    public:
    explicit ExhibitNotFoundException(const std::string& message);
};

}  // namespace museum
