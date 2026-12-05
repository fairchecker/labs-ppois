#pragma once

#include <string>

#include "logistics/constants.hpp"

/**
 * @file client.hpp
 * @brief Client declaration.
 */

namespace logistics {

/**
 * @class Client
 * @brief Company that orders transportation services.
 */
class Client {
    public:
    /**
     * @brief Creates a client.
     * @throws InvalidClientException for an empty required field or invalid limit/rating.
     */
    Client(std::string id, std::string companyName, std::string contactPerson, double creditLimit,
           double balance, double rating);

    /// @brief Returns the client identifier.
    const std::string& Id() const { return id_; }

    /// @brief Returns the company name.
    const std::string& CompanyName() const { return companyName_; }

    /// @brief Returns the contact person.
    const std::string& ContactPerson() const { return contactPerson_; }

    /// @brief Returns the credit limit.
    double CreditLimit() const { return creditLimit_; }

    /// @brief Returns the current balance, possibly negative when credit is used.
    double Balance() const { return balance_; }

    /// @brief Returns the client rating in [0, 5].
    double Rating() const { return rating_; }

    /**
     * @brief Checks whether the client can cover a charge.
     * @param amount amount to charge.
     */
    bool CanAfford(double amount) const;

    /**
     * @brief Charges the client account.
     * @throws InsufficientFundsException when the credit limit would be exceeded.
     * @throws InvalidClientException when the amount is not positive.
     */
    void Charge(double amount);

    /**
     * @brief Adds funds to the balance.
     * @throws InvalidClientException when the amount is not positive.
     */
    void TopUp(double amount);

    /**
     * @brief Updates the client rating.
     * @throws InvalidClientException when the rating is out of range.
     */
    void UpdateRating(double rating);

    /// @brief Checks whether the client is reliable and has no debt.
    bool IsReliable() const;

    /// @brief Builds a one-line client summary.
    std::string Describe() const;

    private:
    std::string id_;
    std::string companyName_;
    std::string contactPerson_;
    double creditLimit_;
    double balance_;
    double rating_;
};

}  // namespace logistics
