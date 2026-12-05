#include "logistics/service_quality_monitor.hpp"

#include <algorithm>
#include <utility>

#include "logistics/service_quality_monitor.hpp"
#include "logistics/route_planner.hpp"
#include "logistics/notification.hpp"
#include "logistics/incident_report.hpp"
#include "logistics/exceptions.hpp"

namespace logistics {

namespace {

constexpr double kExcellentOnTimePercent = 90.0;

}  // namespace

void ServiceQualityMonitor::RecordFeedback(const CustomerFeedback& feedback) {
    feedbacks_.push_back(feedback);
}

void ServiceQualityMonitor::RecordDelivery(bool late) {
    ++totalDeliveries_;
    if (late) {
        ++lateDeliveries_;
    }
}

double ServiceQualityMonitor::AverageRating() const {
    if (feedbacks_.empty()) {
        return 0.0;
    }
    double total = 0.0;
    for (const CustomerFeedback& feedback : feedbacks_) {
        total += feedback.Rating();
    }
    return total / static_cast<double>(feedbacks_.size());
}

double ServiceQualityMonitor::OnTimeRate() const {
    if (totalDeliveries_ == 0) {
        return 0.0;
    }
    const int onTime = totalDeliveries_ - lateDeliveries_;
    return static_cast<double>(onTime) / static_cast<double>(totalDeliveries_) * kServicePercentScale;
}

std::string ServiceQualityMonitor::QualityGrade() const {
    const double rating = AverageRating();
    const double onTimeRate = OnTimeRate();
    if (rating >= kExcellentQualityScore && onTimeRate >= kExcellentOnTimePercent) {
        return "A";
    }
    if (rating >= kAcceptableQualityScore) {
        return "B";
    }
    return "C";
}

}  // namespace logistics
