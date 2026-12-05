#pragma once

#include <string>
#include <vector>

#include "logistics/constants.hpp"

/**
 * @file payment.hpp
 * @brief Payment declaration.
 */

namespace logistics {

/// @brief Payment instrument used by a client.
enum class PaymentMethod { Card, BankTransfer, Cash, Credit };

/**
 * @class Payment
 * @brief Money transfer applied to an invoice.
 */
class Payment {
    public:
    /**
     * @brief Creates a payment.
     * @throws InvalidPaymentException for an empty identifier/reference or invalid amount/day.
     */
    Payment(std::string id, std::string invoiceId, double amount, PaymentMethod method, int paidDay,
            std::string reference);

    /// @brief Returns the payment identifier.
    const std::string& Id() const { return id_; }

    /// @brief Returns the invoice identifier.
    const std::string& InvoiceId() const { return invoiceId_; }

    /// @brief Returns the transferred amount.
    double Amount() const { return amount_; }

    /// @brief Returns the payment method.
    PaymentMethod Method() const { return method_; }

    /// @brief Returns the payment day.
    int PaidDay() const { return paidDay_; }

    /// @brief Returns the bank reference.
    const std::string& Reference() const { return reference_; }

    /**
     * @brief Checks whether the payment covers an expected amount.
     * @param expectedAmount expected invoice amount.
     */
    bool IsComplete(double expectedAmount) const;

    /**
     * @brief Checks whether the payment is still refundable.
     * @param currentDay current calendar day.
     * @param windowDays refund window in days.
     */
    bool IsRefundable(int currentDay, int windowDays) const;

    /// @brief Returns the payment method name.
    std::string MethodName() const;

    /// @brief Builds a one-line payment summary.
    std::string Describe() const;

    private:
    std::string id_;
    std::string invoiceId_;
    double amount_;
    PaymentMethod method_;
    int paidDay_;
    std::string reference_;
};

}  // namespace logistics
