#include "museum/invalid_budget_exception.hpp"

namespace museum {

InvalidBudgetException::InvalidBudgetException(const std::string& message) : MuseumException(message) {}

}  // namespace museum
