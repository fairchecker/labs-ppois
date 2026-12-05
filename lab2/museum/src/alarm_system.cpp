#include "museum/alarm_system.hpp"

#include <algorithm>
#include <utility>

#include "museum/access_card.hpp"
#include "museum/access_log.hpp"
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

AlarmSystem::AlarmSystem(std::string code) : code_(std::move(code)) {
    if (code_.empty()) {
        throw SecurityException("alarm code must not be empty");
    }
}

bool AlarmSystem::Arm() {
    if (triggered_) {
        throw SecurityException("cannot arm a triggered alarm");
    }
    if (armed_) {
        return false;
    }
    armed_ = true;
    return true;
}

void AlarmSystem::Trigger() {
    if (!armed_) {
        throw SecurityException("cannot trigger a disarmed alarm");
    }
    triggered_ = true;
}

bool AlarmSystem::Reset(const std::string& code) {
    if (code != code_) {
        throw SecurityException("wrong alarm code");
    }
    if (!triggered_) {
        return false;
    }
    triggered_ = false;
    armed_ = false;
    return true;
}

bool AlarmSystem::Disarm(const std::string& code) {
    if (code != code_) {
        throw SecurityException("wrong alarm code");
    }
    if (!armed_) {
        return false;
    }
    armed_ = false;
    return true;
}

}  // namespace museum
