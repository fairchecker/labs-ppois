#include "logistics/tariff.hpp"

#include <algorithm>
#include <utility>

#include "logistics/tariff.hpp"
#include "logistics/invoice.hpp"
#include "logistics/payment.hpp"
#include "logistics/pricing_engine.hpp"
#include "logistics/insurance_policy.hpp"
#include "logistics/claim.hpp"
#include "logistics/company_finance.hpp"
#include "logistics/tax_calculator.hpp"
#include "logistics/salary.hpp"
#include "logistics/exceptions.hpp"

namespace logistics {

namespace {

constexpr double kPercentScaleLocal = kFinancePercentScale;

constexpr double kZero = 0.0;

bool IsNonNegative(double value) { return value >= kZero; }

}  // namespace

Tariff::Tariff(std::string id, std::string cargoType, double pricePerKm, double minimumCharge,
               double weightRatePerKg, double volumeRatePerM3)
    : id_(std::move(id)),
      cargoType_(std::move(cargoType)),
      pricePerKm_(pricePerKm),
      minimumCharge_(minimumCharge),
      weightRatePerKg_(weightRatePerKg),
      volumeRatePerM3_(volumeRatePerM3) {
    const bool ratesValid = IsNonNegative(pricePerKm_) && IsNonNegative(minimumCharge_) &&
                            IsNonNegative(weightRatePerKg_) && IsNonNegative(volumeRatePerM3_);
    if (id_.empty() || cargoType_.empty() || !ratesValid) {
        throw InvalidTariffException("Tariff requires an identifier, cargo type and non-negative rates");
    }
}

double Tariff::Calculate(double distanceKm, double weightKg, double volumeM3) const {
    if (distanceKm <= 0.0 || weightKg <= 0.0 || volumeM3 <= 0.0) {
        throw InvalidTariffException("Tariff measures must be positive");
    }
    const double distanceCost = distanceKm * pricePerKm_;
    const double weightCost = weightKg * weightRatePerKg_;
    const double volumeCost = volumeM3 * volumeRatePerM3_;
    return std::max(minimumCharge_, distanceCost + weightCost + volumeCost);
}

double Tariff::WithFuelSurcharge(double percent) const {
    if (percent < 0.0) {
        throw InvalidTariffException("Fuel surcharge cannot be negative");
    }
    return pricePerKm_ * (1.0 + percent / kPercentScaleLocal);
}

bool Tariff::IsApplicable(const std::string& cargoType) const { return cargoType_ == cargoType; }

}  // namespace logistics
