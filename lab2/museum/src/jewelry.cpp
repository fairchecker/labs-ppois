#include "museum/jewelry.hpp"

#include <utility>

#include "museum/artifact.hpp"
#include "museum/constants.hpp"
#include "museum/exceptions.hpp"
#include "museum/fossil.hpp"
#include "museum/manuscript.hpp"
#include "museum/painting.hpp"
#include "museum/sculpture.hpp"
#include "museum/textile.hpp"
#include "museum/weapon.hpp"

namespace museum {

Jewelry::Jewelry(std::string id, std::string title, std::string epoch, int conditionScore,
                 double appraisedValue, double weightKg, std::string origin,
                 std::string gemstone, double carat, bool authenticated)
    : Artifact(std::move(id), std::move(title), std::move(epoch), conditionScore, appraisedValue,
               "metal", weightKg, std::move(origin)),
      gemstone_(std::move(gemstone)),
      carat_(carat),
      authenticated_(authenticated) {
    if (gemstone_.empty()) {
        throw InvalidExhibitException("jewelry gemstone must not be empty");
    }
    if (carat_ < 0.0) {
        throw InvalidExhibitException("jewelry carat weight must not be negative");
    }
}

std::string Jewelry::Category() const { return "jewelry"; }

double Jewelry::Appraise() const { return AppraisedValue() + carat_ * kCaratPremium; }

bool Jewelry::IsHighValue() const { return Appraise() >= kHighValueThreshold; }

}  // namespace museum
