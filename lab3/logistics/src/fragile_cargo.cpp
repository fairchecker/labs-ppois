#include "logistics/fragile_cargo.hpp"

#include <algorithm>
#include <utility>

#include "logistics/fragile_cargo.hpp"
#include "logistics/cargo.hpp"
#include "logistics/perishable_cargo.hpp"
#include "logistics/hazardous_cargo.hpp"
#include "logistics/oversized_cargo.hpp"
#include "logistics/packaging.hpp"
#include "logistics/cargo_manifest.hpp"
#include "logistics/exceptions.hpp"

namespace logistics {

namespace {

constexpr int kMinPackingGrade = 1;

}  // namespace

FragileCargo::FragileCargo(std::string id, std::string description, double weightKg, double volumeM3,
                           double declaredValue, std::string ownerId, double maxDropHeightCm,
                           int packingGrade)
    : Cargo(std::move(id), std::move(description), weightKg, volumeM3, declaredValue,
            std::move(ownerId)),
      maxDropHeightCm_(maxDropHeightCm),
      packingGrade_(packingGrade) {
    const bool gradeValid = packingGrade_ >= kMinPackingGrade && packingGrade_ <= kMaxPackingGrade;
    if (maxDropHeightCm_ <= 0.0 || !gradeValid) {
        throw InvalidCargoException("Fragile cargo requires a positive drop height and valid grade");
    }
}

bool FragileCargo::IsSecurelyPacked() const { return packingGrade_ >= kSecurePackingGrade; }

std::string FragileCargo::HandlingInstructions() const {
    const std::string protection = IsSecurelyPacked() ? "secure" : "reinforced";
    return "fragile: handle with care, " + protection + " packaging required";
}

}  // namespace logistics
