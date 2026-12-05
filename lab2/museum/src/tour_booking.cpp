#include "museum/tour_booking.hpp"

#include <algorithm>
#include <utility>

#include "museum/tour.hpp"
#include "museum/audio_guide.hpp"
#include "museum/constants.hpp"
#include "museum/exceptions.hpp"
#include "museum/guide.hpp"
#include "museum/visitor_group.hpp"

namespace museum {

TourBooking::TourBooking(std::string tourId, std::string visitorId, int day, double amount)
    : tourId_(std::move(tourId)),
      visitorId_(std::move(visitorId)),
      day_(day),
      amount_(amount) {
    if (tourId_.empty() || visitorId_.empty()) {
        throw BookingException("booking ids must not be empty");
    }
    if (day_ < 0 || amount_ < 0.0) {
        throw BookingException("booking day and amount must not be negative");
    }
}

bool TourBooking::Pay() {
    if (cancelled_) {
        throw BookingException("cannot pay for a cancelled booking");
    }
    if (paid_) {
        return false;
    }
    paid_ = true;
    return true;
}

bool TourBooking::Cancel() {
    if (paid_) {
        throw BookingException("paid bookings cannot be cancelled");
    }
    if (cancelled_) {
        return false;
    }
    cancelled_ = true;
    return true;
}

}  // namespace museum
