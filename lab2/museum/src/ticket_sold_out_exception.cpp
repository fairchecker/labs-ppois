#include "museum/ticket_sold_out_exception.hpp"

namespace museum {

TicketSoldOutException::TicketSoldOutException(const std::string& message) : MuseumException(message) {}

}  // namespace museum
