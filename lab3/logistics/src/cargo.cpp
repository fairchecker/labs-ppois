#include "logistics/cargo.hpp"

#include <algorithm>
#include <utility>

#include "logistics/cargo.hpp"
#include "logistics/fragile_cargo.hpp"
#include "logistics/perishable_cargo.hpp"
#include "logistics/hazardous_cargo.hpp"
#include "logistics/oversized_cargo.hpp"
#include "logistics/packaging.hpp"
#include "logistics/cargo_manifest.hpp"
#include "logistics/exceptions.hpp"

namespace logistics {

Cargo::Cargo(std::string id, std::string description, double weightKg, double volumeM3,
             double declaredValue, std::string ownerId)
    : id_(std::move(id)),
      description_(std::move(description)),
      weightKg_(weightKg),
      volumeM3_(volumeM3),
      declaredValue_(declaredValue),
      ownerId_(std::move(ownerId)) {
    const bool measuresValid = weightKg_ > 0.0 && volumeM3_ > 0.0 && declaredValue_ >= 0.0;
    if (id_.empty() || description_.empty() || ownerId_.empty() || !measuresValid) {
        throw InvalidCargoException("Cargo requires an identifier, description, owner and measures");
    }
}

double Cargo::DensityKgPerM3() const { return weightKg_ / volumeM3_; }

bool Cargo::IsOverweight(double limitKg) const { return weightKg_ > limitKg; }

double Cargo::ValuePerKg() const { return declaredValue_ / weightKg_; }

std::string Cargo::Describe() const {
    return Category() + ": " + description_ + ", " + std::to_string(weightKg_) + " kg";
}

}  // namespace logistics
