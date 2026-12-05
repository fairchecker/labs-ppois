#pragma once

#include <string>
#include <vector>

#include "logistics/constants.hpp"

#include "logistics/employee.hpp"

/**
 * @file accountant.hpp
 * @brief Accountant declaration.
 */

namespace logistics {

/**
 * @class Accountant
 * @brief Applies tax rates and registers processed invoices.
 */
class Accountant : public Employee {
    public:
    /**
     * @brief Creates an accountant.
     * @throws InvalidClientException when the tax rate is out of range.
     */
    Accountant(std::string id, std::string fullName, std::string phone, std::string email,
               std::string employeeId, int hiredYear, double monthlySalary, double taxRatePercent);

    /// @brief Returns the applied tax rate.
    double TaxRatePercent() const { return taxRatePercent_; }

    /// @brief Returns the number of processed invoices.
    int ProcessedInvoices() const { return processedInvoices_; }

    /**
     * @brief Applies the tax rate to a gross amount.
     * @param grossAmount amount before tax.
     */
    double NetAmount(double grossAmount) const;

    /// @brief Registers one processed invoice.
    void RegisterInvoice();

    /// @brief Returns the role name.
    std::string Role() const override { return "accountant"; }

    private:
    double taxRatePercent_;
    int processedInvoices_;
};

}  // namespace logistics
