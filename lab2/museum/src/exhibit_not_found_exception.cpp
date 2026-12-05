#include "museum/exhibit_not_found_exception.hpp"

namespace museum {

ExhibitNotFoundException::ExhibitNotFoundException(const std::string& message) : MuseumException(message) {}

}  // namespace museum
