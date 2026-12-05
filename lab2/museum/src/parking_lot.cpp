#include "museum/parking_lot.hpp"

#include <algorithm>
#include <utility>

#include "museum/access_card.hpp"
#include "museum/access_log.hpp"
#include "museum/alarm_system.hpp"
#include "museum/cafe.hpp"
#include "museum/climate_log.hpp"
#include "museum/constants.hpp"
#include "museum/exceptions.hpp"
#include "museum/feedback_board.hpp"
#include "museum/incident.hpp"
#include "museum/security_camera.hpp"
#include "museum/security_system.hpp"
#include "museum/visitor.hpp"
#include "museum/visitor_feedback.hpp"

namespace museum {

ParkingLot::ParkingLot(int capacity, double hourlyFee)
    : capacity_(capacity), hourlyFee_(hourlyFee) {
    if (capacity_ <= 0 || hourlyFee_ < 0.0) {
        throw FacilityException("parking capacity and fee are invalid");
    }
}

void ParkingLot::Park() {
    if (IsFull()) {
        throw FacilityException("parking lot is full");
    }
    ++occupied_;
}

bool ParkingLot::Leave() {
    if (occupied_ == 0) {
        return false;
    }
    --occupied_;
    return true;
}

double ParkingLot::Fee(int hours) const {
    if (hours <= 0) {
        throw FacilityException("parking hours must be positive");
    }
    return static_cast<double>(hours) * hourlyFee_;
}

bool ParkingLot::IsFull() const { return occupied_ >= capacity_; }

}  // namespace museum
