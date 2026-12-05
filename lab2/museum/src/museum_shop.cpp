#include "museum/museum_shop.hpp"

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

namespace museum {

bool MuseumShop::AddItem(const ShopItem& item) {
    for (const ShopItem& existing : items_) {
        if (existing.Name() == item.Name()) {
            return false;
        }
    }
    items_.push_back(item);
    return true;
}

double MuseumShop::SellItem(const std::string& name, int count) {
    for (ShopItem& item : items_) {
        if (item.Name() == name) {
            const double revenue = item.Sell(count);
            revenue_ += revenue;
            return revenue;
        }
    }
    throw InvalidShopItemException("unknown shop item: " + name);
}

int MuseumShop::TotalStock() const {
    int total = 0;
    for (const ShopItem& item : items_) {
        total += item.Stock();
    }
    return total;
}

}  // namespace museum
