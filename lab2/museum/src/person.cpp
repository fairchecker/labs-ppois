#include "museum/person.hpp"

#include <utility>

#include "museum/employee.hpp"
#include "museum/constants.hpp"
#include "museum/exceptions.hpp"

namespace museum {

Person::Person(std::string id, std::string fullName, int age)
    : id_(std::move(id)), fullName_(std::move(fullName)), age_(age) {
    if (id_.empty() || fullName_.empty()) {
        throw InvalidPersonException("person id and name must not be empty");
    }
    if (age_ < 0) {
        throw InvalidPersonException("person age must not be negative");
    }
}

bool Person::IsAdult() const { return age_ >= kAdultAge; }

std::string Person::Describe() const {
    return Role() + ": " + fullName_ + " (" + id_ + "), age " + std::to_string(age_);
}

}  // namespace museum
