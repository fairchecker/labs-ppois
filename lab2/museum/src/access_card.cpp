#include "museum/access_card.hpp"

#include <algorithm>
#include <utility>

#include "museum/access_log.hpp"
#include "museum/alarm_system.hpp"
#include "museum/cafe.hpp"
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

AccessCard::AccessCard(std::string id, std::string ownerId, int level)
    : id_(std::move(id)), ownerId_(std::move(ownerId)), level_(level) {
    if (id_.empty() || ownerId_.empty()) {
        throw SecurityException("access card id and owner id must not be empty");
    }
    if (level_ < 1 || level_ > kMaxAccessLevel) {
        throw SecurityException("access card level must be in [1, 3]");
    }
}

bool AccessCard::Activate() {
    if (active_) {
        return false;
    }
    active_ = true;
    return true;
}

bool AccessCard::Deactivate() {
    if (!active_) {
        return false;
    }
    active_ = false;
    return true;
}

bool AccessCard::HasLevel(int requiredLevel) const {
    if (requiredLevel < 1 || requiredLevel > kMaxAccessLevel) {
        throw SecurityException("required access level must be in [1, 3]");
    }
    return active_ && level_ >= requiredLevel;
}

}  // namespace museum
