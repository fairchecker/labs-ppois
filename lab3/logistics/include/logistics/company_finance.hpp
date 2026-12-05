#pragma once

#include <string>
#include <vector>

#include "logistics/constants.hpp"

/**
 * @file company_finance.hpp
 * @brief CompanyFinance declaration.
 */

namespace logistics {

/**
 * @class CompanyFinance
 * @brief Cash balance, revenue, expenses and tax obligations.
 */
class CompanyFinance {
    public:
    /**
     * @brief Creates the finance ledger.
     * @throws InvalidPaymentException for invalid monetary values or tax rate.
     */
    CompanyFinance(double balance, double revenue, double expenses, double taxRatePercent);

    /// @brief Returns the cash balance.
    double Balance() const { return balance_; }

    /// @brief Returns accumulated revenue.
    double Revenue() const { return revenue_; }

    /// @brief Returns accumulated expenses.
    double Expenses() const { return expenses_; }

    /// @brief Returns the profit tax rate.
    double TaxRatePercent() const { return taxRatePercent_; }

    /// @brief Returns the profit tax already paid.
    double TaxPaid() const { return taxPaid_; }

    /**
     * @brief Records revenue and increases the balance.
     * @throws InvalidPaymentException when the amount is not positive.
     */
    void RecordRevenue(double amount);

    /**
     * @brief Records an expense and decreases the balance.
     * @throws InsufficientFundsException when the balance is too small.
     */
    void RecordExpense(double amount);

    /// @brief Returns revenue minus expenses.
    double GrossProfit() const;

    /// @brief Returns the tax due on the gross profit.
    double TaxAmount() const;

    /// @brief Returns profit after tax.
    double NetProfit() const;

    /**
     * @brief Pays the profit tax.
     * @throws InsufficientFundsException when the balance cannot cover the tax.
     */
    void PayTax();

    /// @brief Checks whether the balance covers the tax due.
    bool IsSolvent() const;

    private:
    double balance_;
    double revenue_;
    double expenses_;
    double taxRatePercent_;
    double taxPaid_;
};

}  // namespace logistics
