#include "logistics/cargo_manifest.hpp"

#include <algorithm>
#include <utility>

#include "logistics/cargo_manifest.hpp"
#include "logistics/cargo.hpp"
#include "logistics/fragile_cargo.hpp"
#include "logistics/perishable_cargo.hpp"
#include "logistics/hazardous_cargo.hpp"
#include "logistics/oversized_cargo.hpp"
#include "logistics/packaging.hpp"
#include "logistics/exceptions.hpp"

namespace logistics {

CargoManifest::CargoManifest(double maxWeightKg) : maxWeightKg_(maxWeightKg) {
    if (maxWeightKg_ <= 0.0) {
        throw InvalidCargoException("Manifest weight limit must be positive");
    }
}

void CargoManifest::AddCargo(const Cargo& cargo) {
    const auto found = std::find(cargoIds_.begin(), cargoIds_.end(), cargo.Id());
    if (found != cargoIds_.end()) {
        throw InvalidCargoException("Cargo already exists in the manifest");
    }
    if (totalWeightKg_ + cargo.WeightKg() > maxWeightKg_) {
        throw CargoOverweightException("Manifest weight limit would be exceeded");
    }
    cargoIds_.push_back(cargo.Id());
    totalWeightKg_ += cargo.WeightKg();
    totalValue_ += cargo.DeclaredValue();
}

bool CargoManifest::RemoveCargo(const Cargo& cargo) {
    const auto found = std::find(cargoIds_.begin(), cargoIds_.end(), cargo.Id());
    if (found == cargoIds_.end()) {
        return false;
    }
    cargoIds_.erase(found);
    totalWeightKg_ -= cargo.WeightKg();
    totalValue_ -= cargo.DeclaredValue();
    return true;
}

double CargoManifest::AverageValuePerKg() const {
    if (totalWeightKg_ <= 0.0) {
        return 0.0;
    }
    return totalValue_ / totalWeightKg_;
}

}  // namespace logistics
