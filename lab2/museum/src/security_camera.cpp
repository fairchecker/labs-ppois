#include "museum/security_camera.hpp"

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
#include "museum/security_system.hpp"
#include "museum/visitor.hpp"
#include "museum/visitor_feedback.hpp"

namespace museum {

SecurityCamera::SecurityCamera(std::string id, std::string zone, int resolutionP)
    : id_(std::move(id)), zone_(std::move(zone)), resolutionP_(resolutionP) {
    if (id_.empty() || zone_.empty()) {
        throw SecurityException("camera id and zone must not be empty");
    }
    if (resolutionP_ <= 0) {
        throw SecurityException("camera resolution must be positive");
    }
}

bool SecurityCamera::StartRecording() {
    if (recording_) {
        return false;
    }
    recording_ = true;
    return true;
}

bool SecurityCamera::StopRecording() {
    if (!recording_) {
        return false;
    }
    recording_ = false;
    return true;
}

std::string SecurityCamera::CaptureFrame() const {
    if (!recording_) {
        throw SecurityException("camera is not recording");
    }
    return "frame:" + id_;
}

bool SecurityCamera::IsHighResolution() const { return resolutionP_ >= kHighResolutionP; }

}  // namespace museum
