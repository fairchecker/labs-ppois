#pragma once

#include <string>
#include <vector>

#include "logistics/constants.hpp"

/**
 * @file notification.hpp
 * @brief Notification declaration.
 */

namespace logistics {

/**
 * @class Notification
 * @brief Message delivered to a client over a channel.
 */
class Notification {
    public:
    /**
     * @brief Creates an unsent notification.
     * @throws InvalidClientException for an empty recipient or channel.
     */
    Notification(std::string recipientId, std::string message, std::string channel);

    /// @brief Returns the recipient identifier.
    const std::string& RecipientId() const { return recipientId_; }

    /// @brief Returns the message text.
    const std::string& Message() const { return message_; }

    /// @brief Returns the delivery channel.
    const std::string& Channel() const { return channel_; }

    /// @brief Checks whether the message was sent.
    bool IsSent() const { return sent_; }

    /**
     * @brief Sends the notification.
     * @throws InvalidClientException when the message is empty.
     */
    void Send();

    /**
     * @brief Shortens a copy of the message to a character limit.
     * @param maxChars maximum length, including the ellipsis.
     * @throws InvalidClientException when the limit is too small.
     */
    std::string Shorten(int maxChars) const;

    private:
    std::string recipientId_;
    std::string message_;
    std::string channel_;
    bool sent_;
};

}  // namespace logistics
