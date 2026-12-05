#pragma once

#include <string>

#include "museum/museum_exception.hpp"

namespace museum {

/// Thrown when a loan agreement is invalid.
class LoanException : public MuseumException {
    public:
    explicit LoanException(const std::string& message);
};

}  // namespace museum
