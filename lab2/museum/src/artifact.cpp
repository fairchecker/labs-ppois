#include "museum/artifact.hpp"

#include <utility>

#include "museum/constants.hpp"
#include "museum/exceptions.hpp"
#include "museum/fossil.hpp"
#include "museum/jewelry.hpp"
#include "museum/manuscript.hpp"
#include "museum/painting.hpp"
#include "museum/sculpture.hpp"
#include "museum/textile.hpp"
#include "museum/weapon.hpp"

namespace museum {

Artifact::Artifact(std::string id, std::string title, std::string epoch, int conditionScore,
                   double appraisedValue, std::string material, double weightKg,
                   std::string origin)
    : Exhibit(std::move(id), std::move(title), std::move(epoch), conditionScore, appraisedValue),
      material_(std::move(material)),
      weightKg_(weightKg),
      origin_(std::move(origin)) {
    if (material_.empty() || origin_.empty()) {
        throw InvalidExhibitException("artifact material and origin must not be empty");
    }
    if (weightKg_ < 0.0) {
        throw InvalidExhibitException("artifact weight must not be negative");
    }
}

std::string Artifact::Category() const { return "artifact"; }

void Artifact::MoveTo(const std::string& roomId) {
    if (roomId.empty()) {
        throw InvalidExhibitException("target room id must not be empty");
    }
    locationRoomId_ = roomId;
}

bool Artifact::IsFragile() const {
    return material_ == "glass" || material_ == "ceramic" || weightKg_ < 1.0;
}

}  // namespace museum
