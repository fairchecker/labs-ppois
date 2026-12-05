#pragma once

#include <string>

#include "museum/museum_exception.hpp"

namespace museum {

/// Thrown when a budget record is malformed.
class InvalidBudgetException : public MuseumException {
    public:
    explicit InvalidBudgetException(const std::string& message);
};

}  // namespace museum
