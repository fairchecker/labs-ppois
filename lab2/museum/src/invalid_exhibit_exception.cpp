#include "museum/invalid_exhibit_exception.hpp"

namespace museum {

InvalidExhibitException::InvalidExhibitException(const std::string& message) : MuseumException(message) {}

}  // namespace museum
