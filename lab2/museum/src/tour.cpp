#include "museum/tour.hpp"

#include <algorithm>
#include <utility>

#include "museum/audio_guide.hpp"
#include "museum/constants.hpp"
#include "museum/exceptions.hpp"
#include "museum/guide.hpp"
#include "museum/tour_booking.hpp"
#include "museum/visitor_group.hpp"

namespace museum {

Tour::Tour(std::string id, std::string guideId, std::string routeName, int maxVisitors,
           double price)
    : id_(std::move(id)),
      guideId_(std::move(guideId)),
      routeName_(std::move(routeName)),
      maxVisitors_(maxVisitors),
      price_(price) {
    if (id_.empty() || guideId_.empty() || routeName_.empty()) {
        throw BookingException("tour id, guide id and route must not be empty");
    }
    if (maxVisitors_ <= 0 || price_ < 0.0) {
        throw BookingException("tour capacity and price are invalid");
    }
}

bool Tour::Book(Visitor& visitor) {
    if (IsFull()) {
        throw BookingException("tour is full");
    }
    if (!visitor.CanAfford(price_)) {
        throw BookingException("visitor cannot afford the tour");
    }
    ++bookedVisitors_;
    return true;
}

bool Tour::Cancel() {
    if (bookedVisitors_ == 0) {
        return false;
    }
    --bookedVisitors_;
    return true;
}

bool Tour::AssignGuide(const Guide& guide) {
    if (guideId_ == guide.Id()) {
        return false;
    }
    guideId_ = guide.Id();
    return true;
}

bool Tour::IsFull() const { return bookedVisitors_ >= maxVisitors_; }

double Tour::Revenue() const { return static_cast<double>(bookedVisitors_) * price_; }

}  // namespace museum
