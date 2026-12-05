#include "museum/sculpture.hpp"

#include <utility>

#include "museum/artifact.hpp"
#include "museum/constants.hpp"
#include "museum/exceptions.hpp"
#include "museum/fossil.hpp"
#include "museum/jewelry.hpp"
#include "museum/manuscript.hpp"
#include "museum/painting.hpp"
#include "museum/textile.hpp"
#include "museum/weapon.hpp"

namespace museum {

Sculpture::Sculpture(std::string id, std::string title, std::string epoch, int conditionScore,
                     double appraisedValue, double weightKg, std::string origin,
                     std::string material, double heightCm, bool hasPedestal,
                     bool outdoorSuitable)
    : Artifact(std::move(id), std::move(title), std::move(epoch), conditionScore, appraisedValue,
               std::move(material), weightKg, std::move(origin)),
      heightCm_(heightCm),
      hasPedestal_(hasPedestal),
      outdoorSuitable_(outdoorSuitable) {
    if (heightCm_ <= 0.0) {
        throw InvalidExhibitException("sculpture height must be positive");
    }
}

std::string Sculpture::Category() const { return "sculpture"; }

double Sculpture::VolumeEstimate() const {
    constexpr double kFootprintSquareMetres = 0.25;
    return heightCm_ / kCentimetresPerMetre * kFootprintSquareMetres;
}

}  // namespace museum
