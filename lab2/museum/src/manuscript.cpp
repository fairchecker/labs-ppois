#include "museum/manuscript.hpp"

#include <utility>

#include "museum/artifact.hpp"
#include "museum/constants.hpp"
#include "museum/exceptions.hpp"
#include "museum/fossil.hpp"
#include "museum/jewelry.hpp"
#include "museum/painting.hpp"
#include "museum/sculpture.hpp"
#include "museum/textile.hpp"
#include "museum/weapon.hpp"

namespace museum {

Manuscript::Manuscript(std::string id, std::string title, std::string epoch, int conditionScore,
                       double appraisedValue, double weightKg, std::string origin, int pageCount,
                       std::string language, int publicationYear)
    : Artifact(std::move(id), std::move(title), std::move(epoch), conditionScore, appraisedValue,
               "paper", weightKg, std::move(origin)),
      pageCount_(pageCount),
      language_(std::move(language)),
      publicationYear_(publicationYear) {
    if (pageCount_ <= 0) {
        throw InvalidExhibitException("manuscript page count must be positive");
    }
    if (language_.empty()) {
        throw InvalidExhibitException("manuscript language must not be empty");
    }
    if (publicationYear_ < 0) {
        throw InvalidExhibitException("manuscript year must not be negative");
    }
}

std::string Manuscript::Category() const { return "manuscript"; }

bool Manuscript::IsRare() const {
    return publicationYear_ < kRareManuscriptYear || pageCount_ > kRareManuscriptPages;
}

bool Manuscript::ReadableBy(const std::string& language) const { return language_ == language; }

}  // namespace museum
