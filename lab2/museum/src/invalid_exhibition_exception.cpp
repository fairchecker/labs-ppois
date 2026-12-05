#include "museum/invalid_exhibition_exception.hpp"

namespace museum {

InvalidExhibitionException::InvalidExhibitionException(const std::string& message) : MuseumException(message) {}

}  // namespace museum
