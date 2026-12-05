#include "museum/guide.hpp"

#include <utility>

#include "museum/curator.hpp"
#include "museum/exceptions.hpp"
#include "museum/researcher.hpp"
#include "museum/restorer.hpp"

namespace museum {

namespace {
/// Validates a guide rating against the supported range.
void ValidateRating(double rating) {
    if (rating < kMinRating || rating > kMaxRating) {
        throw InvalidRatingException("rating must be in [1, 5]");
    }
}
}  // namespace

Guide::Guide(std::string id, std::string fullName, int age, double monthlySalary,
             int hiredYear, std::string departmentId, std::vector<std::string> languages,
             double rating)
    : Employee(std::move(id), std::move(fullName), age, monthlySalary, hiredYear,
               std::move(departmentId)),
      languages_(std::move(languages)),
      rating_(rating) {
    ValidateRating(rating_);
}

std::string Guide::Role() const { return "guide"; }

bool Guide::Speaks(const std::string& language) const {
    for (const std::string& spokenLanguage : languages_) {
        if (spokenLanguage == language) {
            return true;
        }
    }
    return false;
}

bool Guide::AddLanguage(const std::string& language) {
    if (language.empty()) {
        throw InvalidPersonException("language must not be empty");
    }
    if (Speaks(language)) {
        return false;
    }
    languages_.push_back(language);
    return true;
}

void Guide::UpdateRating(double rating) {
    ValidateRating(rating);
    rating_ = rating;
}

}  // namespace museum
