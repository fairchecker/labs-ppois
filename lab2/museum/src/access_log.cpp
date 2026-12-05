#include "museum/access_log.hpp"

#include <algorithm>
#include <utility>

#include "museum/access_card.hpp"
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

AccessLog::AccessLog(std::string personId, std::string zone, int day)
    : personId_(std::move(personId)), zone_(std::move(zone)), day_(day) {
    if (personId_.empty() || zone_.empty()) {
        throw SecurityException("access log person id and zone must not be empty");
    }
    if (day_ < 0) {
        throw SecurityException("access log day must not be negative");
    }
}

bool AccessLog::Grant() {
    if (granted_) {
        return false;
    }
    granted_ = true;
    return true;
}

bool AccessLog::Deny() {
    if (!granted_) {
        return false;
    }
    granted_ = false;
    return true;
}

}  // namespace museum
