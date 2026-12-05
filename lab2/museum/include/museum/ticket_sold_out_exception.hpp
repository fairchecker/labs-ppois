#pragma once

#include <string>

#include "museum/museum_exception.hpp"

namespace museum {

/// Thrown when no more tickets are available.
class TicketSoldOutException : public MuseumException {
    public:
    explicit TicketSoldOutException(const std::string& message);
};

}  // namespace museum
