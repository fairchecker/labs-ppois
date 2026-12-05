#include "logistics/oversized_cargo.hpp"

#include <algorithm>
#include <utility>

#include "logistics/oversized_cargo.hpp"
#include "logistics/cargo.hpp"
#include "logistics/fragile_cargo.hpp"
#include "logistics/perishable_cargo.hpp"
#include "logistics/hazardous_cargo.hpp"
#include "logistics/packaging.hpp"
#include "logistics/cargo_manifest.hpp"
#include "logistics/exceptions.hpp"

namespace logistics {

OversizedCargo::OversizedCargo(std::string id, std::string description, double weightKg,
                               double volumeM3, double declaredValue, std::string ownerId,
                               double lengthCm, double widthCm, double heightCm)
    : Cargo(std::move(id), std::move(description), weightKg, volumeM3, declaredValue,
            std::move(ownerId)),
      lengthCm_(lengthCm),
      widthCm_(widthCm),
      heightCm_(heightCm) {
    if (lengthCm_ <= 0.0 || widthCm_ <= 0.0 || heightCm_ <= 0.0) {
        throw InvalidCargoException("Oversized cargo requires positive dimensions");
    }
}

double OversizedCargo::LongestSideCm() const {
    return std::max({lengthCm_, widthCm_, heightCm_});
}

bool OversizedCargo::NeedsPermit() const { return LongestSideCm() > kOversizeSideThresholdCm; }

}  // namespace logistics
