#include "museum/invalid_department_exception.hpp"

namespace museum {

InvalidDepartmentException::InvalidDepartmentException(const std::string& message) : MuseumException(message) {}

}  // namespace museum
