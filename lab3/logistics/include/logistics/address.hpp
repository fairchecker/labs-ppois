#pragma once

#include <string>
#include <vector>

#include "logistics/constants.hpp"

#include "logistics/geo_point.hpp"

/**
 * @file address.hpp
 * @brief Address declaration.
 */

namespace logistics {

/**
 * @class Address
 * @brief Postal address with a geographic location.
 */
class Address {
    public:
    /**
     * @brief Creates an address.
     * @throws InvalidRouteException when a required part is empty.
     */
    Address(std::string street, std::string city, std::string postalCode, GeoPoint location);

    /// @brief Returns the street and building number.
    const std::string& Street() const { return street_; }

    /// @brief Returns the city name.
    const std::string& City() const { return city_; }

    /// @brief Returns the postal code.
    const std::string& PostalCode() const { return postalCode_; }

    /// @brief Returns the geographic location.
    const GeoPoint& Location() const { return location_; }

    /**
     * @brief Formats the address for reports.
     * @return "street, city postalCode".
     */
    std::string Format() const;

    /**
     * @brief Checks whether both addresses belong to the same city.
     * @param other address to compare with.
     */
    bool IsSameCity(const Address& other) const;

    /**
     * @brief Distance to another address.
     * @param other target address.
     * @return distance in kilometres.
     */
    double DistanceTo(const Address& other) const;

    private:
    std::string street_;
    std::string city_;
    std::string postalCode_;
    GeoPoint location_;
};

}  // namespace logistics
