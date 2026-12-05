#include "museum/shop_item.hpp"

#include <utility>

#include "museum/budget.hpp"
#include "museum/constants.hpp"
#include "museum/donation.hpp"
#include "museum/exceptions.hpp"
#include "museum/exhibit.hpp"
#include "museum/expense.hpp"
#include "museum/grant.hpp"
#include "museum/insurance_policy.hpp"
#include "museum/invoice.hpp"
#include "museum/loan_agreement.hpp"
#include "museum/museum_shop.hpp"

namespace museum {

ShopItem::ShopItem(std::string name, double price, int stock, std::string category)
    : name_(std::move(name)), price_(price), stock_(stock), category_(std::move(category)) {
    if (name_.empty() || category_.empty()) {
        throw InvalidShopItemException("shop item name and category must not be empty");
    }
    if (price_ < 0.0 || stock_ < 0) {
        throw InvalidShopItemException("shop item price and stock must not be negative");
    }
}

double ShopItem::Sell(int count) {
    if (count <= 0) {
        throw InvalidShopItemException("sale count must be positive");
    }
    if (stock_ < count) {
        throw InvalidShopItemException("insufficient stock for sale");
    }
    stock_ -= count;
    return static_cast<double>(count) * price_;
}

void ShopItem::Restock(int count) {
    if (count <= 0) {
        throw InvalidShopItemException("restock count must be positive");
    }
    stock_ += count;
}

bool ShopItem::IsLowStock() const { return stock_ <= kLowStockLevel; }

}  // namespace museum
