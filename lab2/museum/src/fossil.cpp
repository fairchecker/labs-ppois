#include "museum/fossil.hpp"

#include <utility>

#include "museum/artifact.hpp"
#include "museum/constants.hpp"
#include "museum/exceptions.hpp"
#include "museum/jewelry.hpp"
#include "museum/manuscript.hpp"
#include "museum/painting.hpp"
#include "museum/sculpture.hpp"
#include "museum/textile.hpp"
#include "museum/weapon.hpp"

namespace museum {

Fossil::Fossil(std::string id, std::string title, std::string epoch, int conditionScore,
               double appraisedValue, double weightKg, std::string origin, std::string species,
               std::string era, double ageThousandYears)
    : Artifact(std::move(id), std::move(title), std::move(epoch), conditionScore, appraisedValue,
               "stone", weightKg, std::move(origin)),
      species_(std::move(species)),
      era_(std::move(era)),
      ageThousandYears_(ageThousandYears) {
    if (species_.empty() || era_.empty()) {
        throw InvalidExhibitException("fossil species and era must not be empty");
    }
    if (ageThousandYears_ < 0.0) {
        throw InvalidExhibitException("fossil age must not be negative");
    }
}

std::string Fossil::Category() const { return "fossil"; }

bool Fossil::IsPrehistoric() const { return ageThousandYears_ > kPrehistoricThousandYears; }

std::string Fossil::EraDescription() const {
    return era_ + " era, " + std::to_string(ageThousandYears_) + " thousand years old";
}

}  // namespace museum
