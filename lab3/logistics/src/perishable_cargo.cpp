#include "logistics/perishable_cargo.hpp"

#include <algorithm>
#include <utility>

#include "logistics/perishable_cargo.hpp"
#include "logistics/cargo.hpp"
#include "logistics/fragile_cargo.hpp"
#include "logistics/hazardous_cargo.hpp"
#include "logistics/oversized_cargo.hpp"
#include "logistics/packaging.hpp"
#include "logistics/cargo_manifest.hpp"
#include "logistics/exceptions.hpp"

namespace logistics {

PerishableCargo::PerishableCargo(std::string id, std::string description, double weightKg,
                                 double volumeM3, double declaredValue, std::string ownerId,
                                 double minTemperatureC, double maxTemperatureC, int shelfLifeHours)
    : Cargo(std::move(id), std::move(description), weightKg, volumeM3, declaredValue,
            std::move(ownerId)),
      minTemperatureC_(minTemperatureC),
      maxTemperatureC_(maxTemperatureC),
      shelfLifeHours_(shelfLifeHours) {
    if (minTemperatureC_ >= maxTemperatureC_ || shelfLifeHours_ <= 0) {
        throw InvalidCargoException("Perishable cargo requires a valid temperature range and shelf life");
    }
}

bool PerishableCargo::IsTemperatureCompatible(double temperatureC) const {
    return temperatureC >= minTemperatureC_ && temperatureC <= maxTemperatureC_;
}

bool PerishableCargo::IsExpired(int hoursInTransit) const {
    return hoursInTransit >= shelfLifeHours_;
}

int PerishableCargo::RemainingShelfLifeHours(int elapsedHours) const {
    const int remaining = shelfLifeHours_ - elapsedHours;
    return std::max(0, remaining);
}

}  // namespace logistics
