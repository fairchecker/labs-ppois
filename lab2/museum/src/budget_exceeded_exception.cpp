#include "museum/budget_exceeded_exception.hpp"

namespace museum {

BudgetExceededException::BudgetExceededException(const std::string& message) : MuseumException(message) {}

}  // namespace museum
