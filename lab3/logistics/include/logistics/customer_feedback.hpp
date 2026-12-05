#pragma once

#include <string>

#include "logistics/constants.hpp"

/**
 * @file customer_feedback.hpp
 * @brief CustomerFeedback declaration.
 */

namespace logistics {

/**
 * @class CustomerFeedback
 * @brief Rating and comment left after a delivery.
 */
class CustomerFeedback {
    public:
    /**
     * @brief Creates a feedback entry.
     * @throws InvalidClientException for an empty identifier or invalid rating.
     */
    CustomerFeedback(std::string id, std::string clientId, std::string orderId, double rating,
                     std::string comment);

    /// @brief Returns the feedback identifier.
    const std::string& Id() const { return id_; }

    /// @brief Returns the client identifier.
    const std::string& ClientId() const { return clientId_; }

    /// @brief Returns the reviewed order identifier.
    const std::string& OrderId() const { return orderId_; }

    /// @brief Returns the rating in [0, 5].
    double Rating() const { return rating_; }

    /// @brief Returns the comment text.
    const std::string& Comment() const { return comment_; }

    /// @brief Checks whether the rating is positive.
    bool IsPositive() const;

    /// @brief Checks whether the rating is a complaint.
    bool IsComplaint() const;

    /// @brief Builds a one-line feedback summary.
    std::string Summary() const;

    private:
    std::string id_;
    std::string clientId_;
    std::string orderId_;
    double rating_;
    std::string comment_;
};

}  // namespace logistics
