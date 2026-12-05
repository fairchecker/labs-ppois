#pragma once

/**
 * @file constants.hpp
 * @brief Shared domain constants of the logistics model.
 */

namespace logistics {

/// @brief Upper bound of the fragility grade scale.
inline constexpr int kMaxPackingGrade = 5;

/// @brief Minimum grade that counts as secure fragile packaging.
inline constexpr int kSecurePackingGrade = 3;

/// @brief Longest side above which cargo is treated as oversized, in centimetres.
inline constexpr double kOversizeSideThresholdCm = 250.0;

/// @brief Default weight limit of a manifest, in kilograms.
inline constexpr double kDefaultManifestWeightKg = 100000.0;

/// @brief Rating at or above which a client is considered reliable.
inline constexpr double kReliableClientRating = 4.0;

/// @brief Rating at or above which feedback is positive.
inline constexpr double kPositiveFeedbackRating = 4.0;

/// @brief Rating at or below which feedback is a complaint.
inline constexpr double kComplaintRating = 2.0;

/// @brief Loyalty points earned per currency unit of spend.
inline constexpr double kLoyaltyPointsPerCurrency = 0.1;

/// @brief Maximum loyalty tier.
inline constexpr int kMaxLoyaltyTier = 3;

/// @brief Fuel surcharge applied by the default pricing engine.
inline constexpr double kDefaultFuelSurchargePercent = 5.0;

/// @brief Profit tax rate used by the default finance ledger.
inline constexpr double kDefaultTaxRatePercent = 20.0;

/// @brief Percentage scale shared by financial calculations.
inline constexpr double kFinancePercentScale = 100.0;

/// @brief Earth radius used by the great-circle distance formula, in kilometres.
inline constexpr double kEarthRadiusKm = 6371.0;

/// @brief Minimum latitude accepted by GeoPoint.
inline constexpr double kMinLatitude = -90.0;

/// @brief Maximum latitude accepted by GeoPoint.
inline constexpr double kMaxLatitude = 90.0;

/// @brief Minimum longitude accepted by GeoPoint.
inline constexpr double kMinLongitude = -180.0;

/// @brief Maximum longitude accepted by GeoPoint.
inline constexpr double kMaxLongitude = 180.0;

/// @brief Shortest route still counted as a short haul, in kilometres.
inline constexpr double kLongHaulThresholdKm = 500.0;

/// @brief Highest accepted loyalty tier, reused as the tier ceiling.
inline constexpr double kMaxOrderPrice = 1000000.0;

/// @brief Quality grade boundary for an excellent service score.
inline constexpr double kExcellentQualityScore = 4.5;

/// @brief Quality grade boundary for an acceptable service score.
inline constexpr double kAcceptableQualityScore = 3.5;

/// @brief Percentage scale shared by service metrics.
inline constexpr double kServicePercentScale = 100.0;

/// @brief Highest accepted hour of the day.
inline constexpr int kHoursPerDay = 24;

/// @brief Minimal allowed driving experience, in years.
inline constexpr int kMinDrivingExperienceYears = 1;

/// @brief Fuel consumed by a truck per 100 km, in litres.
inline constexpr double kTruckFuelPer100Km = 24.0;

/// @brief Fuel consumed by a van per 100 km, in litres.
inline constexpr double kVanFuelPer100Km = 11.0;

/// @brief Fuel consumed by a refrigerated truck per 100 km, in litres.
inline constexpr double kRefrigeratedFuelPer100Km = 29.0;

/// @brief Percentage divisor used by utilization calculations.
inline constexpr double kPercentScale = 100.0;

/// @brief Maximum accepted driving license category count.
inline constexpr int kMaxLicenseValidityDays = 3650;

/// @brief Maximum accepted hour of the day, shared by scheduling code.
inline constexpr double kWarehousePercentScale = 100.0;

}  // namespace logistics
