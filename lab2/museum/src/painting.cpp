#include "museum/painting.hpp"

#include <utility>

#include "museum/artifact.hpp"
#include "museum/constants.hpp"
#include "museum/exceptions.hpp"
#include "museum/fossil.hpp"
#include "museum/jewelry.hpp"
#include "museum/manuscript.hpp"
#include "museum/sculpture.hpp"
#include "museum/textile.hpp"
#include "museum/weapon.hpp"

namespace museum {

Painting::Painting(std::string id, std::string title, std::string epoch, int conditionScore,
                   double appraisedValue, double weightKg, std::string origin,
                   std::string artist, std::string technique, double widthCm, double heightCm)
    : Artifact(std::move(id), std::move(title), std::move(epoch), conditionScore, appraisedValue,
               "canvas", weightKg, std::move(origin)),
      artist_(std::move(artist)),
      technique_(std::move(technique)),
      widthCm_(widthCm),
      heightCm_(heightCm) {
    if (artist_.empty()) {
        throw InvalidExhibitException("painting artist must not be empty");
    }
    if (widthCm_ <= 0.0 || heightCm_ <= 0.0) {
        throw InvalidExhibitException("painting dimensions must be positive");
    }
}

std::string Painting::Category() const { return "painting"; }

double Painting::Area() const { return widthCm_ * heightCm_; }

bool Painting::IsLarge() const { return Area() > kLargePaintingAreaCm2; }

}  // namespace museum
