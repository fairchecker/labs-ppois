#include "museum/library_exception.hpp"

namespace museum {

LibraryException::LibraryException(const std::string& message) : MuseumException(message) {}

}  // namespace museum
