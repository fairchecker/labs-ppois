#include "logistics/hazardous_cargo.hpp"

#include <algorithm>
#include <utility>

#include "logistics/hazardous_cargo.hpp"
#include "logistics/cargo.hpp"
#include "logistics/fragile_cargo.hpp"
#include "logistics/perishable_cargo.hpp"
#include "logistics/oversized_cargo.hpp"
#include "logistics/packaging.hpp"
#include "logistics/cargo_manifest.hpp"
#include "logistics/exceptions.hpp"

namespace logistics {

namespace {

constexpr int kMinHazardClass = 1;

constexpr int kMaxHazardClass = 9;

constexpr int kExplosiveHazardClass = 1;

constexpr int kRadioactiveHazardClass = 7;

bool IsValidHazardClass(int hazardClass) {
    return hazardClass >= kMinHazardClass && hazardClass <= kMaxHazardClass;
}

bool IsExplosiveOrRadioactive(int hazardClass) {
    return hazardClass == kExplosiveHazardClass || hazardClass == kRadioactiveHazardClass;
}

}  // namespace

HazardousCargo::HazardousCargo(std::string id, std::string description, double weightKg,
                               double volumeM3, double declaredValue, std::string ownerId,
                               int hazardClass, std::string unNumber, bool requiresEscort)
    : Cargo(std::move(id), std::move(description), weightKg, volumeM3, declaredValue,
            std::move(ownerId)),
      hazardClass_(hazardClass),
      unNumber_(std::move(unNumber)),
      requiresEscort_(requiresEscort) {
    if (!IsValidHazardClass(hazardClass_) || unNumber_.empty()) {
        throw InvalidCargoException("Hazardous cargo requires a valid UN class and number");
    }
}

bool HazardousCargo::IsCompatibleWith(const HazardousCargo& other) const {
    if (hazardClass_ == other.hazardClass_) {
        return true;
    }
    return !IsExplosiveOrRadioactive(hazardClass_) && !IsExplosiveOrRadioactive(other.hazardClass_);
}

}  // namespace logistics
