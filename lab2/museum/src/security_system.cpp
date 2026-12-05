#include "museum/security_system.hpp"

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
#include "museum/parking_lot.hpp"
#include "museum/security_camera.hpp"
#include "museum/visitor.hpp"
#include "museum/visitor_feedback.hpp"

namespace museum {

SecuritySystem::SecuritySystem(std::string disarmCode) : disarmCode_(std::move(disarmCode)) {
    if (disarmCode_.empty()) {
        throw SecurityException("disarm code must not be empty");
    }
}

bool SecuritySystem::Arm() {
    if (armed_) {
        return false;
    }
    armed_ = true;
    return true;
}

bool SecuritySystem::Disarm(const std::string& code) {
    if (code != disarmCode_) {
        throw SecurityException("wrong disarm code");
    }
    if (!armed_) {
        return false;
    }
    armed_ = false;
    return true;
}

void SecuritySystem::ReportIncident(const Incident& incident) { incidents_.push_back(incident); }

std::size_t SecuritySystem::CamerasOnline() const {
    return static_cast<std::size_t>(std::count_if(
        cameras_.begin(), cameras_.end(),
        [](const SecurityCamera& camera) { return camera.IsRecording(); }));
}

void SecuritySystem::LogAccess(const AccessLog& log) { logs_.push_back(log); }

void SecuritySystem::RequireLevel(const AccessCard& card, int requiredLevel) const {
    if (!card.HasLevel(requiredLevel)) {
        throw AccessDeniedException("access card level is insufficient");
    }
}

void SecuritySystem::AddCamera(const SecurityCamera& camera) { cameras_.push_back(camera); }

}  // namespace museum
