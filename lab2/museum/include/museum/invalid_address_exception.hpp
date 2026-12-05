#pragma once

#include <string>

#include "museum/museum_exception.hpp"

namespace museum {

/// Thrown when an address record is malformed.
class InvalidAddressException : public MuseumException {
    public:
    explicit InvalidAddressException(const std::string& message);
};

}  // namespace museum
