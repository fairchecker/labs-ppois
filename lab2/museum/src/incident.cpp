#include "museum/incident.hpp"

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
#include "museum/parking_lot.hpp"
#include "museum/security_camera.hpp"
#include "museum/security_system.hpp"
#include "museum/visitor.hpp"
#include "museum/visitor_feedback.hpp"

namespace museum {

Incident::Incident(std::string id, std::string type, int severity, std::string description)
    : id_(std::move(id)),
      type_(std::move(type)),
      severity_(severity),
      description_(std::move(description)) {
    if (id_.empty() || type_.empty() || description_.empty()) {
        throw SecurityException("incident id, type and description must not be empty");
    }
    if (severity_ < kMinIncidentSeverity || severity_ > kMaxIncidentSeverity) {
        throw SecurityException("incident severity must be in [1, 5]");
    }
}

bool Incident::Resolve() {
    if (resolved_) {
        return false;
    }
    resolved_ = true;
    return true;
}

bool Incident::IsCritical() const { return severity_ >= kCriticalIncidentSeverity; }

void Incident::Escalate() {
    if (severity_ >= kMaxIncidentSeverity) {
        throw SecurityException("incident severity is already maximal");
    }
    ++severity_;
}

}  // namespace museum
