#include "museum/cafe.hpp"

#include <algorithm>
#include <utility>

#include "museum/access_card.hpp"
#include "museum/access_log.hpp"
#include "museum/alarm_system.hpp"
#include "museum/climate_log.hpp"
#include "museum/constants.hpp"
#include "museum/exceptions.hpp"
#include "museum/feedback_board.hpp"
#include "museum/incident.hpp"
#include "museum/parking_lot.hpp"
#include "museum/security_camera.hpp"
#include "museum/security_system.hpp"
#include "museum/visitor.hpp"
#include "museum/visitor_feedback.hpp"

namespace museum {

Cafe::Cafe(std::string name, int seats) : name_(std::move(name)), seats_(seats) {
    if (name_.empty()) {
        throw FacilityException("cafe name must not be empty");
    }
    if (seats_ <= 0) {
        throw FacilityException("cafe seats must be positive");
    }
}

bool Cafe::AddMenuItem(const ShopItem& item) {
    const bool duplicate = std::any_of(menu_.begin(), menu_.end(), [&item](const ShopItem& stored) {
        return stored.Name() == item.Name();
    });
    if (duplicate) {
        return false;
    }
    menu_.push_back(item);
    return true;
}

double Cafe::Sell(const std::string& name, int count) {
    for (ShopItem& item : menu_) {
        if (item.Name() == name) {
            const double revenue = item.Sell(count);
            revenue_ += revenue;
            return revenue;
        }
    }
    throw FacilityException("unknown menu item: " + name);
}

bool Cafe::SeatGuests(int guests) const {
    if (guests < 0) {
        throw FacilityException("guest count must not be negative");
    }
    return guests <= seats_;
}

}  // namespace museum
