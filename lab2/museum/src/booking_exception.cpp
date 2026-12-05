#include "museum/booking_exception.hpp"

namespace museum {

BookingException::BookingException(const std::string& message) : MuseumException(message) {}

}  // namespace museum
