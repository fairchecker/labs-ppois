#pragma once

#include <string>

#include "museum/museum_exception.hpp"

namespace museum {

/// Thrown when a person lacks the required access level.
class AccessDeniedException : public MuseumException {
    public:
    explicit AccessDeniedException(const std::string& message);
};

}  // namespace museum
