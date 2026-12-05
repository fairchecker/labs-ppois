#include "museum/visitor_group.hpp"

#include <algorithm>
#include <utility>

#include "museum/tour.hpp"
#include "museum/audio_guide.hpp"
#include "museum/constants.hpp"
#include "museum/exceptions.hpp"
#include "museum/guide.hpp"
#include "museum/tour_booking.hpp"

namespace museum {

VisitorGroup::VisitorGroup(std::string id, std::string schoolName, int size,
                           std::string guideId)
    : id_(std::move(id)),
      schoolName_(std::move(schoolName)),
      size_(size),
      guideId_(std::move(guideId)) {
    if (id_.empty() || schoolName_.empty()) {
        throw BookingException("group id and school name must not be empty");
    }
    if (size_ <= 0) {
        throw BookingException("group size must be positive");
    }
}

bool VisitorGroup::AddMember(Visitor& visitor) {
    if (IsFull()) {
        return false;
    }
    const bool alreadyMember = std::find(memberIds_.begin(), memberIds_.end(), visitor.Id()) !=
                               memberIds_.end();
    if (alreadyMember) {
        return false;
    }
    memberIds_.push_back(visitor.Id());
    return true;
}

bool VisitorGroup::IsFull() const {
    return memberIds_.size() >= static_cast<std::size_t>(size_);
}

bool VisitorGroup::NeedsGuide() const { return guideId_.empty(); }

bool VisitorGroup::AssignGuide(const Guide& guide) {
    if (guideId_ == guide.Id()) {
        return false;
    }
    guideId_ = guide.Id();
    return true;
}

}  // namespace museum
