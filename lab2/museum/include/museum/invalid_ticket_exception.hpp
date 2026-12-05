#pragma once

#include <string>

#include "museum/museum_exception.hpp"

namespace museum {

/// Thrown when a ticket record is malformed.
class InvalidTicketException : public MuseumException {
    public:
    explicit InvalidTicketException(const std::string& message);
};

}  // namespace museum
