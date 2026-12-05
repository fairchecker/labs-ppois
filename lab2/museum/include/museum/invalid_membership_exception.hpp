#pragma once

#include <string>

#include "museum/museum_exception.hpp"

namespace museum {

/// Thrown when a membership record is malformed.
class InvalidMembershipException : public MuseumException {
    public:
    explicit InvalidMembershipException(const std::string& message);
};

}  // namespace museum
