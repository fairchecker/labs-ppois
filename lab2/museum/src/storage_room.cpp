#include "museum/storage_room.hpp"

#include <utility>

#include "museum/department.hpp"
#include "museum/constants.hpp"
#include "museum/curator.hpp"
#include "museum/exceptions.hpp"
#include "museum/exhibit.hpp"
#include "museum/showcase.hpp"

namespace museum {

namespace {
/// Finds an identifier in a vector of identifiers.
bool ContainsId(const std::vector<std::string>& ids, const std::string& id) {
    for (const std::string& storedId : ids) {
        if (storedId == id) {
            return true;
        }
    }
    return false;
}
/// Removes an identifier from a vector of identifiers.
bool EraseId(std::vector<std::string>& ids, const std::string& id) {
    for (auto iterator = ids.begin(); iterator != ids.end(); ++iterator) {
        if (*iterator == id) {
            ids.erase(iterator);
            return true;
        }
    }
    return false;
}
}  // namespace

StorageRoom::StorageRoom(std::string id, int capacity, double temperature, double humidity)
    : id_(std::move(id)), capacity_(capacity), temperature_(temperature), humidity_(humidity) {
    if (id_.empty() || capacity_ <= 0) {
        throw InvalidExhibitException("storage room id must not be empty and capacity must be positive");
    }
}

bool StorageRoom::Store(const std::string& exhibitId) {
    if (exhibitId.empty()) {
        throw InvalidExhibitException("exhibit id must not be empty");
    }
    if (ContainsId(exhibitIds_, exhibitId) || IsFull()) {
        return false;
    }
    exhibitIds_.push_back(exhibitId);
    return true;
}

bool StorageRoom::Remove(const std::string& exhibitId) {
    return EraseId(exhibitIds_, exhibitId);
}

bool StorageRoom::IsFull() const {
    return exhibitIds_.size() >= static_cast<std::size_t>(capacity_);
}

bool StorageRoom::ClimateOk() const {
    const bool temperatureOk =
        temperature_ >= kMinStorageTemperature && temperature_ <= kMaxStorageTemperature;
    const bool humidityOk = humidity_ >= kMinStorageHumidity && humidity_ <= kMaxStorageHumidity;
    return temperatureOk && humidityOk;
}

}  // namespace museum
