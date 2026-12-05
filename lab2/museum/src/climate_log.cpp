#include "museum/climate_log.hpp"

#include <algorithm>
#include <utility>

#include "museum/access_card.hpp"
#include "museum/access_log.hpp"
#include "museum/alarm_system.hpp"
#include "museum/cafe.hpp"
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

ClimateLog::ClimateLog(double minTemperature, double maxTemperature)
    : minTemperature_(minTemperature), maxTemperature_(maxTemperature) {
    if (minTemperature_ < kMinClimateTemperature || maxTemperature_ > kMaxClimateTemperature ||
        minTemperature_ > maxTemperature_) {
        throw ClimateException("climate range is invalid");
    }
}

void ClimateLog::Record(double temperature) {
    if (temperature < kMinClimateTemperature || temperature > kMaxClimateTemperature) {
        throw ClimateException("temperature reading is implausible");
    }
    readings_.push_back(temperature);
}

bool ClimateLog::IsStable() const {
    if (readings_.empty()) {
        throw ClimateException("no climate readings recorded");
    }
    const auto minimum = std::min_element(readings_.begin(), readings_.end());
    const auto maximum = std::max_element(readings_.begin(), readings_.end());
    return (*maximum - *minimum) <= kStableTemperatureSwing;
}

double ClimateLog::Average() const {
    if (readings_.empty()) {
        throw ClimateException("no climate readings recorded");
    }
    double total = 0.0;
    for (const double reading : readings_) {
        total += reading;
    }
    return total / static_cast<double>(readings_.size());
}

}  // namespace museum
