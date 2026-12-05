#include "museum/invalid_rating_exception.hpp"

namespace museum {

InvalidRatingException::InvalidRatingException(const std::string& message) : MuseumException(message) {}

}  // namespace museum
