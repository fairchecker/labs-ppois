#include "museum/invalid_ticket_exception.hpp"

namespace museum {

InvalidTicketException::InvalidTicketException(const std::string& message) : MuseumException(message) {}

}  // namespace museum
