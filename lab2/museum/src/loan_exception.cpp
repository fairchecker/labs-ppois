#include "museum/loan_exception.hpp"

namespace museum {

LoanException::LoanException(const std::string& message) : MuseumException(message) {}

}  // namespace museum
