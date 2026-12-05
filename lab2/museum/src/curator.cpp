#include "museum/curator.hpp"

#include <utility>

#include "museum/exceptions.hpp"
#include "museum/guide.hpp"
#include "museum/researcher.hpp"
#include "museum/restorer.hpp"

namespace museum {

Curator::Curator(std::string id, std::string fullName, int age, double monthlySalary,
                 int hiredYear, std::string departmentId, std::string specialty)
    : Employee(std::move(id), std::move(fullName), age, monthlySalary, hiredYear,
               std::move(departmentId)),
      specialty_(std::move(specialty)) {}

std::string Curator::Role() const { return "curator"; }

bool Curator::AssignExhibit(const std::string& exhibitId) {
    if (exhibitId.empty()) {
        throw InvalidExhibitException("exhibit id must not be empty");
    }
    for (const std::string& assignedId : managedExhibitIds_) {
        if (assignedId == exhibitId) {
            return false;
        }
    }
    managedExhibitIds_.push_back(exhibitId);
    return true;
}

std::size_t Curator::ManagedExhibitCount() const { return managedExhibitIds_.size(); }

}  // namespace museum
