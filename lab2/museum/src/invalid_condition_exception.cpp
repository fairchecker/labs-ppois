#include "museum/invalid_condition_exception.hpp"

namespace museum {

InvalidConditionException::InvalidConditionException(const std::string& message) : MuseumException(message) {}

}  // namespace museum
