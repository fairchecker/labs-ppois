#include "museum/research_exception.hpp"

namespace museum {

ResearchException::ResearchException(const std::string& message) : MuseumException(message) {}

}  // namespace museum
