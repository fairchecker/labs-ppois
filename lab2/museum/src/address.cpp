#include "museum/address.hpp"

#include <cctype>
#include <utility>

#include "museum/museum.hpp"
#include "museum/exceptions.hpp"

namespace museum {

Address::Address(std::string street, std::string city, std::string postalCode,
                 std::string buildingNumber)
    : street_(std::move(street)),
      city_(std::move(city)),
      postalCode_(std::move(postalCode)),
      buildingNumber_(std::move(buildingNumber)) {
    if (street_.empty() || city_.empty() || postalCode_.empty() || buildingNumber_.empty()) {
        throw InvalidAddressException("address fields must not be empty");
    }
    if (!Validate()) {
        throw InvalidAddressException("postal code must consist of six digits");
    }
}

std::string Address::Format() const {
    return street_ + " " + buildingNumber_ + ", " + postalCode_ + " " + city_;
}

bool Address::IsSameCity(const Address& other) const { return city_ == other.city_; }

bool Address::Validate() const {
    if (postalCode_.size() != 6) {
        return false;
    }
    for (const char character : postalCode_) {
        if (std::isdigit(static_cast<unsigned char>(character)) == 0) {
            return false;
        }
    }
    return true;
}

}  // namespace museum
