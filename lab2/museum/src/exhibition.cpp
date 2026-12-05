#include "museum/exhibition.hpp"

#include <algorithm>
#include <utility>

#include "museum/constants.hpp"
#include "museum/event.hpp"
#include "museum/exceptions.hpp"
#include "museum/exhibit.hpp"
#include "museum/ticket_office.hpp"

namespace museum {

Exhibition::Exhibition(std::string id, std::string title, int startDay, int endDay,
                       double ticketPrice)
    : id_(std::move(id)),
      title_(std::move(title)),
      startDay_(startDay),
      endDay_(endDay),
      ticketPrice_(ticketPrice) {
    if (id_.empty() || title_.empty()) {
        throw InvalidExhibitionException("exhibition id and title must not be empty");
    }
    if (startDay_ < 0 || endDay_ < startDay_) {
        throw InvalidExhibitionException("exhibition dates are invalid");
    }
    if (ticketPrice_ < 0.0) {
        throw InvalidExhibitionException("ticket price must not be negative");
    }
}

bool Exhibition::AddExhibit(const std::string& exhibitId) {
    if (exhibitId.empty()) {
        throw InvalidExhibitException("exhibit id must not be empty");
    }
    if (std::find(exhibitIds_.begin(), exhibitIds_.end(), exhibitId) != exhibitIds_.end()) {
        return false;
    }
    exhibitIds_.push_back(exhibitId);
    return true;
}

bool Exhibition::AddExhibit(const Exhibit& exhibit) { return AddExhibit(exhibit.Id()); }

bool Exhibition::IsActiveOn(int day) const { return day >= startDay_ && day <= endDay_; }

int Exhibition::DurationDays() const { return endDay_ - startDay_ + 1; }

double Exhibition::ExpectedRevenue(int visitors) const {
    if (visitors < 0) {
        throw InvalidExhibitionException("visitor count must not be negative");
    }
    return static_cast<double>(visitors) * ticketPrice_;
}

}  // namespace museum
