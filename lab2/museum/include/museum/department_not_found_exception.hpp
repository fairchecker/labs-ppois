#pragma once

#include <string>

#include "museum/museum_exception.hpp"

namespace museum {

/// Thrown when a department cannot be found.
class DepartmentNotFoundException : public MuseumException {
    public:
    explicit DepartmentNotFoundException(const std::string& message);
};

}  // namespace museum
