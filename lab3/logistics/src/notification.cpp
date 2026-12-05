#include "logistics/notification.hpp"

#include <algorithm>
#include <utility>

#include "logistics/notification.hpp"
#include "logistics/route_planner.hpp"
#include "logistics/service_quality_monitor.hpp"
#include "logistics/incident_report.hpp"
#include "logistics/exceptions.hpp"

namespace logistics {

namespace {

constexpr int kEllipsisLength = 3;

constexpr int kMinimumShortenedLength = 4;

}  // namespace

Notification::Notification(std::string recipientId, std::string message, std::string channel)
    : recipientId_(std::move(recipientId)),
      message_(std::move(message)),
      channel_(std::move(channel)),
      sent_(false) {
    if (recipientId_.empty() || channel_.empty()) {
        throw InvalidClientException("Notification requires a recipient and a channel");
    }
}

void Notification::Send() {
    if (message_.empty()) {
        throw InvalidClientException("Cannot send an empty notification");
    }
    sent_ = true;
}

std::string Notification::Shorten(int maxChars) const {
    if (maxChars < kMinimumShortenedLength) {
        throw InvalidClientException("Notification limit is too small");
    }
    if (static_cast<int>(message_.size()) <= maxChars) {
        return message_;
    }
    const std::size_t kept = static_cast<std::size_t>(maxChars - kEllipsisLength);
    return message_.substr(0, kept) + "...";
}

}  // namespace logistics
