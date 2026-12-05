#pragma once

#include <string>

#include "museum/museum_exception.hpp"

namespace museum {

/// Thrown when a climate reading is implausible.
class ClimateException : public MuseumException {
    public:
    explicit ClimateException(const std::string& message);
};

}  // namespace museum
