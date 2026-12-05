#include "museum/invalid_shop_item_exception.hpp"

namespace museum {

InvalidShopItemException::InvalidShopItemException(const std::string& message) : MuseumException(message) {}

}  // namespace museum
