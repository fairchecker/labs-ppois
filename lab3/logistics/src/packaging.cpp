#include "logistics/packaging.hpp"

#include <algorithm>
#include <utility>

#include "logistics/packaging.hpp"
#include "logistics/cargo.hpp"
#include "logistics/fragile_cargo.hpp"
#include "logistics/perishable_cargo.hpp"
#include "logistics/hazardous_cargo.hpp"
#include "logistics/oversized_cargo.hpp"
#include "logistics/cargo_manifest.hpp"
#include "logistics/exceptions.hpp"

namespace logistics {

Packaging::Packaging(PackagingType type, double costPerUnit, int units)
    : type_(type), costPerUnit_(costPerUnit), units_(units) {
    if (costPerUnit_ < 0.0 || units_ < 0) {
        throw InvalidCargoException("Packaging requires non-negative cost and units");
    }
}

double Packaging::TotalCost() const { return costPerUnit_ * units_; }

void Packaging::AddUnits(int units) {
    if (units <= 0) {
        throw InvalidCargoException("Packaging units to add must be positive");
    }
    units_ += units;
}

bool Packaging::IsReusable() const {
    return type_ == PackagingType::Crate || type_ == PackagingType::Pallet;
}

std::string Packaging::TypeName() const {
    switch (type_) {
        case PackagingType::Box:
            return "box";
        case PackagingType::Crate:
            return "crate";
        case PackagingType::Pallet:
            return "pallet";
        case PackagingType::Bag:
            return "bag";
    }
    return "unknown";
}

}  // namespace logistics
