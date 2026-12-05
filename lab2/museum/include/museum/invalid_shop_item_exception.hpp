#pragma once

#include <string>

#include "museum/museum_exception.hpp"

namespace museum {

/// Thrown when a shop operation is invalid.
class InvalidShopItemException : public MuseumException {
    public:
    explicit InvalidShopItemException(const std::string& message);
};

}  // namespace museum
