#include "museum/textile.hpp"

#include <utility>

#include "museum/artifact.hpp"
#include "museum/constants.hpp"
#include "museum/exceptions.hpp"
#include "museum/fossil.hpp"
#include "museum/jewelry.hpp"
#include "museum/manuscript.hpp"
#include "museum/painting.hpp"
#include "museum/sculpture.hpp"
#include "museum/weapon.hpp"

namespace museum {

Textile::Textile(std::string id, std::string title, std::string epoch, int conditionScore,
                 double appraisedValue, double weightKg, std::string origin,
                 std::string fabric, double lengthCm, double widthCm)
    : Artifact(std::move(id), std::move(title), std::move(epoch), conditionScore, appraisedValue,
               fabric, weightKg, std::move(origin)),
      fabric_(std::move(fabric)),
      lengthCm_(lengthCm),
      widthCm_(widthCm) {
    if (fabric_.empty()) {
        throw InvalidExhibitException("textile fabric must not be empty");
    }
    if (lengthCm_ <= 0.0 || widthCm_ <= 0.0) {
        throw InvalidExhibitException("textile dimensions must be positive");
    }
}

std::string Textile::Category() const { return "textile"; }

double Textile::Area() const { return lengthCm_ * widthCm_; }

bool Textile::NeedsClimateControl() const {
    return fabric_ == "silk" || fabric_ == "wool" || fabric_ == "leather";
}

}  // namespace museum
