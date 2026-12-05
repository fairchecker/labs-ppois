#include "logistics/shipment.hpp"

#include <algorithm>
#include <utility>

#include "logistics/shipment.hpp"
#include "logistics/order.hpp"
#include "logistics/express_order.hpp"
#include "logistics/bulk_order.hpp"
#include "logistics/delivery_slot.hpp"
#include "logistics/order_registry.hpp"
#include "logistics/exceptions.hpp"

namespace logistics {

Shipment::Shipment(std::string id, std::string orderId, std::string vehicleId,
                   std::string driverId, std::string routeId)
    : id_(std::move(id)),
      orderId_(std::move(orderId)),
      vehicleId_(std::move(vehicleId)),
      driverId_(std::move(driverId)),
      routeId_(std::move(routeId)),
      departureDay_(-1),
      arrivalDay_(-1),
      status_(ShipmentStatus::Planned) {
    if (id_.empty() || orderId_.empty() || vehicleId_.empty() || driverId_.empty() ||
        routeId_.empty()) {
        throw InvalidShipmentException("Shipment requires order, vehicle, driver and route identifiers");
    }
}

void Shipment::Depart(int day) {
    if (status_ != ShipmentStatus::Planned || day < 0) {
        throw InvalidShipmentException("Only a planned shipment can depart on a valid day");
    }
    departureDay_ = day;
    status_ = ShipmentStatus::InTransit;
}

void Shipment::Arrive(int day) {
    const bool canArrive = status_ == ShipmentStatus::InTransit || status_ == ShipmentStatus::Delayed;
    if (!canArrive || day < departureDay_) {
        throw InvalidShipmentException("Shipment cannot arrive in its current state");
    }
    arrivalDay_ = day;
    status_ = ShipmentStatus::Delivered;
}

void Shipment::MarkDelayed() {
    if (status_ != ShipmentStatus::InTransit) {
        throw InvalidShipmentException("Only a shipment in transit can be delayed");
    }
    status_ = ShipmentStatus::Delayed;
}

void Shipment::ReassignVehicle(const std::string& vehicleId) {
    if (status_ != ShipmentStatus::Planned || vehicleId.empty()) {
        throw InvalidShipmentException("Vehicle can only be reassigned before departure");
    }
    vehicleId_ = vehicleId;
}

int Shipment::TransitDays(int currentDay) const {
    if (status_ == ShipmentStatus::Planned) {
        return 0;
    }
    if (status_ == ShipmentStatus::Delivered) {
        return arrivalDay_ - departureDay_;
    }
    return std::max(0, currentDay - departureDay_);
}

std::string Shipment::Describe() const {
    return "shipment " + id_ + " of order " + orderId_ + " by vehicle " + vehicleId_;
}

}  // namespace logistics
