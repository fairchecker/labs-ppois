#pragma once

#include <string>

#include "museum/museum_exception.hpp"

namespace museum {

/// Thrown when an insurance policy cannot cover a claim.
class InsuranceException : public MuseumException {
    public:
    explicit InsuranceException(const std::string& message);
};

}  // namespace museum
