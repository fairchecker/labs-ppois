#include "museum/museum_exception.hpp"

namespace museum {

MuseumException::MuseumException(const std::string& message) : std::runtime_error(message) {}

}  // namespace museum
