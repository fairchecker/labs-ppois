#include "logistics/incident_report.hpp"

#include <algorithm>
#include <utility>

#include "logistics/incident_report.hpp"
#include "logistics/route_planner.hpp"
#include "logistics/notification.hpp"
#include "logistics/service_quality_monitor.hpp"
#include "logistics/exceptions.hpp"

namespace logistics {

namespace {

std::string SeverityName(IncidentSeverity severity) {
    switch (severity) {
        case IncidentSeverity::Low:
            return "low";
        case IncidentSeverity::Medium:
            return "medium";
        case IncidentSeverity::High:
            return "high";
        case IncidentSeverity::Critical:
            return "critical";
    }
    return "unknown";
}

bool IsValidSeverity(IncidentSeverity severity) {
    return severity == IncidentSeverity::Low || severity == IncidentSeverity::Medium ||
           severity == IncidentSeverity::High || severity == IncidentSeverity::Critical;
}

}  // namespace

IncidentReport::IncidentReport(std::string id, std::string shipmentId, std::string kind,
                               IncidentSeverity severity, int day)
    : id_(std::move(id)),
      shipmentId_(std::move(shipmentId)),
      kind_(std::move(kind)),
      severity_(severity),
      day_(day),
      resolved_(false) {
    if (id_.empty() || shipmentId_.empty() || kind_.empty() || day_ < 0 ||
        !IsValidSeverity(severity_)) {
        throw InvalidShipmentException("Incident report has an invalid identifier, kind or severity");
    }
}

void IncidentReport::Escalate() {
    if (resolved_) {
        throw InvalidShipmentException("A resolved incident cannot be escalated");
    }
    switch (severity_) {
        case IncidentSeverity::Low:
            severity_ = IncidentSeverity::Medium;
            return;
        case IncidentSeverity::Medium:
            severity_ = IncidentSeverity::High;
            return;
        case IncidentSeverity::High:
            severity_ = IncidentSeverity::Critical;
            return;
        case IncidentSeverity::Critical:
            throw InvalidShipmentException("Incident is already critical");
    }
}

void IncidentReport::Resolve() {
    if (resolved_) {
        throw InvalidShipmentException("Incident is already resolved");
    }
    resolved_ = true;
}

std::string IncidentReport::Describe() const {
    const std::string state = resolved_ ? "resolved" : "open";
    return kind_ + " (" + SeverityName(severity_) + ") for " + shipmentId_ + ", " + state;
}

}  // namespace logistics
