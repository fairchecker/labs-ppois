#include "museum/invalid_person_exception.hpp"

namespace museum {

InvalidPersonException::InvalidPersonException(const std::string& message) : MuseumException(message) {}

}  // namespace museum
