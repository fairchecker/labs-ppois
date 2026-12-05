#pragma once

#include <string>
#include <vector>

#include "logistics/constants.hpp"

/**
 * @file invoice.hpp
 * @brief Invoice declaration.
 */

namespace logistics {

/**
 * @class Invoice
 * @brief Amount owed by a client for an order.
 */
class Invoice {
    public:
    /**
     * @brief Creates an invoice.
     * @throws InvalidPaymentException for an empty identifier or invalid amount/day.
     */
    Invoice(std::string id, std::string clientId, std::string orderId, double amount,
            int issuedDay, int dueDay);

    /// @brief Returns the invoice identifier.
    const std::string& Id() const { return id_; }

    /// @brief Returns the client identifier.
    const std::string& ClientId() const { return clientId_; }

    /// @brief Returns the order identifier.
    const std::string& OrderId() const { return orderId_; }

    /// @brief Returns the invoiced amount.
    double Amount() const { return amount_; }

    /// @brief Returns the issue day.
    int IssuedDay() const { return issuedDay_; }

    /// @brief Returns the due day.
    int DueDay() const { return dueDay_; }

    /// @brief Checks whether the invoice was paid.
    bool IsPaid() const { return paid_; }

    /**
     * @brief Checks whether the invoice is unpaid and past due.
     * @param currentDay current calendar day.
     */
    bool IsOverdue(int currentDay) const;

    /**
     * @brief Marks the invoice as paid.
     * @throws InvalidPaymentException when it is already paid.
     */
    void MarkPaid();

    /**
     * @brief Days left before the due date.
     * @param currentDay current calendar day.
     */
    int DaysUntilDue(int currentDay) const;

    /// @brief Builds a one-line invoice summary.
    std::string Describe() const;

    private:
    std::string id_;
    std::string clientId_;
    std::string orderId_;
    double amount_;
    int issuedDay_;
    int dueDay_;
    bool paid_;
};

}  // namespace logistics
