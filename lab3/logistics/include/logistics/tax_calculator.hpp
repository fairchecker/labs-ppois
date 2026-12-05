#pragma once

#include <string>
#include <vector>

#include "logistics/constants.hpp"

/**
 * @file tax_calculator.hpp
 * @brief TaxCalculator declaration.
 */

namespace logistics {

/**
 * @class TaxCalculator
 * @brief Progressive-free income tax with a fixed deduction.
 */
class TaxCalculator {
    public:
    /**
     * @brief Creates a calculator.
     * @throws InvalidTariffException for a negative rate or deduction.
     */
    TaxCalculator(double ratePercent, double deduction);

    /// @brief Returns the tax rate.
    double RatePercent() const { return ratePercent_; }

    /// @brief Returns the fixed deduction.
    double Deduction() const { return deduction_; }

    /**
     * @brief Tax due for an income.
     * @param income gross income.
     * @throws InvalidTariffException when income is negative.
     */
    double TaxFor(double income) const;

    /**
     * @brief Effective tax rate for an income.
     * @param income gross income, zero yields a zero rate.
     */
    double EffectiveRate(double income) const;

    private:
    double ratePercent_;
    double deduction_;
};

}  // namespace logistics
