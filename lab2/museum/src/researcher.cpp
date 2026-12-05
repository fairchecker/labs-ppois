#include "museum/researcher.hpp"

#include <utility>

#include "museum/curator.hpp"
#include "museum/exceptions.hpp"
#include "museum/guide.hpp"
#include "museum/restorer.hpp"

namespace museum {

Researcher::Researcher(std::string id, std::string fullName, int age, double monthlySalary,
                       int hiredYear, std::string departmentId, std::string field)
    : Employee(std::move(id), std::move(fullName), age, monthlySalary, hiredYear,
               std::move(departmentId)),
      field_(std::move(field)) {}

std::string Researcher::Role() const { return "researcher"; }

void Researcher::Publish(const std::string& title) {
    if (title.empty()) {
        throw InvalidPersonException("publication title must not be empty");
    }
    publications_.push_back(title);
}

bool Researcher::HasTenure(int currentYear) const {
    return currentYear - HiredYear() >= kTenureYears;
}

}  // namespace museum
