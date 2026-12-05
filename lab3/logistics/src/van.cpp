#include "logistics/van.hpp"

#include <algorithm>
#include <cmath>
#include <utility>

#include "logistics/van.hpp"
#include "logistics/driving_license.hpp"
#include "logistics/maintenance_record.hpp"
#include "logistics/fuel_record.hpp"
#include "logistics/vehicle.hpp"
#include "logistics/truck.hpp"
#include "logistics/refrigerated_truck.hpp"
#include "logistics/trailer.hpp"
#include "logistics/vehicle_fleet.hpp"
#include "logistics/exceptions.hpp"

namespace logistics {

Van::Van(std::string id, std::string plateNumber, double capacityKg, double capacityVolumeM3,
         double odometerKm, double fuelLiters, bool refrigerated, int maxParcelCount)
    : Vehicle(std::move(id), std::move(plateNumber), capacityKg, capacityVolumeM3, odometerKm,
              fuelLiters),
      refrigerated_(refrigerated),
      maxParcelCount_(maxParcelCount) {
    if (maxParcelCount_ <= 0) {
        throw InvalidVehicleException("Van requires a positive parcel limit");
    }
}

bool Van::FitsParcels(int parcelCount) const {
    return parcelCount >= 0 && parcelCount <= maxParcelCount_;
}

}  // namespace logistics
