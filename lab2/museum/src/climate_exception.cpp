#include "museum/climate_exception.hpp"

namespace museum {

ClimateException::ClimateException(const std::string& message) : MuseumException(message) {}

}  // namespace museum
