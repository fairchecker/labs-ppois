#pragma once

#include <string>

#include "museum/museum_exception.hpp"

namespace museum {

/// Thrown when spending would exceed the available budget.
class BudgetExceededException : public MuseumException {
    public:
    explicit BudgetExceededException(const std::string& message);
};

}  // namespace museum
