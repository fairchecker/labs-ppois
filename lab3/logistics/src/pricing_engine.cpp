#include "logistics/pricing_engine.hpp"

#include <algorithm>
#include <utility>

#include "logistics/pricing_engine.hpp"
#include "logistics/invoice.hpp"
#include "logistics/payment.hpp"
#include "logistics/tariff.hpp"
#include "logistics/insurance_policy.hpp"
#include "logistics/claim.hpp"
#include "logistics/company_finance.hpp"
#include "logistics/tax_calculator.hpp"
#include "logistics/salary.hpp"
#include "logistics/exceptions.hpp"

namespace logistics {

namespace {

constexpr double kPercentScaleLocal = kFinancePercentScale;

}  // namespace

PricingEngine::PricingEngine(double fuelSurchargePercent)
    : fuelSurchargePercent_(fuelSurchargePercent) {
    if (fuelSurchargePercent_ < 0.0) {
        throw InvalidTariffException("Fuel surcharge cannot be negative");
    }
}

const Tariff* PricingEngine::FindForOrNull(const std::string& cargoType) const {
    for (const Tariff& tariff : tariffs_) {
        if (tariff.IsApplicable(cargoType)) {
            return &tariff;
        }
    }
    return nullptr;
}

void PricingEngine::AddTariff(const Tariff& tariff) {
    if (FindForOrNull(tariff.CargoType()) != nullptr) {
        throw InvalidTariffException("A tariff for this cargo type already exists");
    }
    tariffs_.push_back(tariff);
}

const Tariff& PricingEngine::FindFor(const std::string& cargoType) const {
    const Tariff* tariff = FindForOrNull(cargoType);
    if (tariff == nullptr) {
        throw InvalidTariffException("No tariff for cargo type " + cargoType);
    }
    return *tariff;
}

double PricingEngine::Quote(const std::string& cargoType, double distanceKm, double weightKg,
                            double volumeM3) const {
    const Tariff& tariff = FindFor(cargoType);
    const double basePrice = tariff.Calculate(distanceKm, weightKg, volumeM3);
    return basePrice * (1.0 + fuelSurchargePercent_ / kPercentScaleLocal);
}

double PricingEngine::AverageBaseRate() const {
    if (tariffs_.empty()) {
        return 0.0;
    }
    double total = 0.0;
    for (const Tariff& tariff : tariffs_) {
        total += tariff.PricePerKm();
    }
    return total / static_cast<double>(tariffs_.size());
}

}  // namespace logistics
