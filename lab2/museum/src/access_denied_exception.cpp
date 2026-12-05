#include "museum/access_denied_exception.hpp"

namespace museum {

AccessDeniedException::AccessDeniedException(const std::string& message) : MuseumException(message) {}

}  // namespace museum
