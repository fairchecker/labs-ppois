#include "museum/facility_exception.hpp"

namespace museum {

FacilityException::FacilityException(const std::string& message) : MuseumException(message) {}

}  // namespace museum
