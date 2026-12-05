#include "museum/insurance_exception.hpp"

namespace museum {

InsuranceException::InsuranceException(const std::string& message) : MuseumException(message) {}

}  // namespace museum
