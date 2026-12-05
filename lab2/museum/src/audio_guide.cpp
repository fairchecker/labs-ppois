#include "museum/audio_guide.hpp"

#include <algorithm>
#include <utility>

#include "museum/tour.hpp"
#include "museum/constants.hpp"
#include "museum/exceptions.hpp"
#include "museum/guide.hpp"
#include "museum/tour_booking.hpp"
#include "museum/visitor_group.hpp"

namespace museum {

AudioGuide::AudioGuide(std::string id, std::string language, int batteryPercent)
    : id_(std::move(id)), language_(std::move(language)), batteryPercent_(batteryPercent) {
    if (id_.empty() || language_.empty()) {
        throw BookingException("audio guide id and language must not be empty");
    }
    if (batteryPercent_ < kMinBatteryPercent || batteryPercent_ > kMaxBatteryPercent) {
        throw BookingException("audio guide battery must be in [0, 100]");
    }
}

bool AudioGuide::Rent(Visitor& visitor) {
    if (!rentedToVisitorId_.empty()) {
        return false;
    }
    if (batteryPercent_ < kMinAudioGuideBattery) {
        throw BookingException("audio guide battery is too low");
    }
    rentedToVisitorId_ = visitor.Id();
    batteryPercent_ -= kMinAudioGuideBattery;
    return true;
}

bool AudioGuide::Return() {
    if (rentedToVisitorId_.empty()) {
        return false;
    }
    rentedToVisitorId_.clear();
    return true;
}

void AudioGuide::Charge(int minutes) {
    if (minutes <= 0) {
        throw BookingException("charging time must be positive");
    }
    batteryPercent_ += minutes / kMinutesPerBatteryPercent;
    if (batteryPercent_ > 100) {
        batteryPercent_ = 100;
    }
}

bool AudioGuide::IsAvailable() const {
    return rentedToVisitorId_.empty() && batteryPercent_ > 0;
}

}  // namespace museum
