#include "museum/restoration_exception.hpp"

namespace museum {

RestorationException::RestorationException(const std::string& message) : MuseumException(message) {}

}  // namespace museum
