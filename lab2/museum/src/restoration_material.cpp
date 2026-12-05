#include "museum/restoration_material.hpp"

#include <algorithm>
#include <utility>

#include "museum/book.hpp"
#include "museum/condition_report.hpp"
#include "museum/constants.hpp"
#include "museum/exceptions.hpp"
#include "museum/exhibit.hpp"
#include "museum/library.hpp"
#include "museum/publication.hpp"
#include "museum/research_project.hpp"
#include "museum/researcher.hpp"
#include "museum/restoration_lab.hpp"

namespace museum {

RestorationMaterial::RestorationMaterial(std::string name, double quantity, double unitCost)
    : name_(std::move(name)), quantity_(quantity), unitCost_(unitCost) {
    if (name_.empty()) {
        throw RestorationException("material name must not be empty");
    }
    if (quantity_ < 0.0 || unitCost_ < 0.0) {
        throw RestorationException("material quantity and cost must not be negative");
    }
}

void RestorationMaterial::Consume(double amount) {
    if (amount <= 0.0 || amount > quantity_) {
        throw RestorationException("material consumption is invalid");
    }
    quantity_ -= amount;
}

void RestorationMaterial::Restock(double amount) {
    if (amount <= 0.0) {
        throw RestorationException("material restock must be positive");
    }
    quantity_ += amount;
}

double RestorationMaterial::TotalValue() const { return quantity_ * unitCost_; }

}  // namespace museum
