#pragma once

#include <string>

#include "museum/museum_exception.hpp"

namespace museum {

/// Thrown when a booking operation cannot be completed.
class BookingException : public MuseumException {
    public:
    explicit BookingException(const std::string& message);
};

}  // namespace museum
