#include "museum/department_not_found_exception.hpp"

namespace museum {

DepartmentNotFoundException::DepartmentNotFoundException(const std::string& message) : MuseumException(message) {}

}  // namespace museum
