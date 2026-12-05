#include "museum/invalid_address_exception.hpp"

namespace museum {

InvalidAddressException::InvalidAddressException(const std::string& message) : MuseumException(message) {}

}  // namespace museum
