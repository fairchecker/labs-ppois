#include "museum/security_exception.hpp"

namespace museum {

SecurityException::SecurityException(const std::string& message) : MuseumException(message) {}

}  // namespace museum
