#pragma once

#include <string>

#include "museum/museum_exception.hpp"

namespace museum {

/// Thrown when a department record is malformed.
class InvalidDepartmentException : public MuseumException {
    public:
    explicit InvalidDepartmentException(const std::string& message);
};

}  // namespace museum
