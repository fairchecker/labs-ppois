#pragma once

#include <string>
#include <vector>

#include "logistics/constants.hpp"

#include "logistics/customer_feedback.hpp"

/**
 * @file service_quality_monitor.hpp
 * @brief ServiceQualityMonitor declaration.
 */

namespace logistics {

/**
 * @class ServiceQualityMonitor
 * @brief Aggregates feedback and delivery punctuality.
 */
class ServiceQualityMonitor {
    public:
    /// @brief Creates an empty monitor.
    ServiceQualityMonitor() = default;

    /// @brief Returns the collected feedback.
    const std::vector<CustomerFeedback>& Feedbacks() const { return feedbacks_; }

    /// @brief Returns the number of late deliveries.
    int LateDeliveries() const { return lateDeliveries_; }

    /// @brief Returns the number of recorded deliveries.
    int TotalDeliveries() const { return totalDeliveries_; }

    /**
     * @brief Records feedback.
     * @param feedback feedback entry.
     */
    void RecordFeedback(const CustomerFeedback& feedback);

    /**
     * @brief Records a delivery and its punctuality.
     * @param late true when the delivery missed its slot.
     */
    void RecordDelivery(bool late);

    /// @brief Returns the average feedback rating, zero without feedback.
    double AverageRating() const;

    /// @brief Returns the on-time delivery percentage, zero without deliveries.
    double OnTimeRate() const;

    /// @brief Returns the quality grade A, B or C.
    std::string QualityGrade() const;

    private:
    std::vector<CustomerFeedback> feedbacks_;
    int lateDeliveries_ = 0;
    int totalDeliveries_ = 0;
};

}  // namespace logistics
