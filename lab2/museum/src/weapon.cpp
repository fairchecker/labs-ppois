#include "museum/weapon.hpp"

#include <utility>

#include "museum/artifact.hpp"
#include "museum/constants.hpp"
#include "museum/exceptions.hpp"
#include "museum/fossil.hpp"
#include "museum/jewelry.hpp"
#include "museum/manuscript.hpp"
#include "museum/painting.hpp"
#include "museum/sculpture.hpp"
#include "museum/textile.hpp"

namespace museum {

Weapon::Weapon(std::string id, std::string title, std::string epoch, int conditionScore,
               double appraisedValue, double weightKg, std::string origin,
               std::string weaponType, int yearMade, bool licenseRequired)
    : Artifact(std::move(id), std::move(title), std::move(epoch), conditionScore, appraisedValue,
               "metal", weightKg, std::move(origin)),
      weaponType_(std::move(weaponType)),
      yearMade_(yearMade),
      licenseRequired_(licenseRequired) {
    if (weaponType_.empty()) {
        throw InvalidExhibitException("weapon type must not be empty");
    }
    if (yearMade_ < 0) {
        throw InvalidExhibitException("weapon year must not be negative");
    }
}

std::string Weapon::Category() const { return "weapon"; }

bool Weapon::IsAntique(int currentYear) const {
    if (currentYear < yearMade_) {
        return false;
    }
    return currentYear - yearMade_ >= kAntiqueYears;
}

}  // namespace museum
