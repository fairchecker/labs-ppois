#include "museum/publication.hpp"

#include <algorithm>
#include <utility>

#include "museum/book.hpp"
#include "museum/condition_report.hpp"
#include "museum/constants.hpp"
#include "museum/exceptions.hpp"
#include "museum/exhibit.hpp"
#include "museum/library.hpp"
#include "museum/research_project.hpp"
#include "museum/researcher.hpp"
#include "museum/restoration_lab.hpp"

namespace museum {

Publication::Publication(std::string title, std::string authorId, int year)
    : title_(std::move(title)), authorId_(std::move(authorId)), year_(year) {
    if (title_.empty() || authorId_.empty()) {
        throw ResearchException("publication title and author id must not be empty");
    }
    if (year_ < 0) {
        throw ResearchException("publication year must not be negative");
    }
}

void Publication::Cite() { ++citations_; }

bool Publication::IsRecent(int currentYear) const {
    return currentYear - year_ <= kRecentPublicationYears;
}

double Publication::ImpactScore(int currentYear) const {
    const int age = std::max(kMinimumPublicationAge, currentYear - year_);
    return static_cast<double>(citations_) / static_cast<double>(age);
}

bool Publication::AuthoredBy(const Researcher& researcher) const {
    return authorId_ == researcher.Id();
}

}  // namespace museum
