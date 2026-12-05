#pragma once

#include <memory>
#include <string>
#include <vector>

#include "logistics/constants.hpp"

/**
 * @file trailer.hpp
 * @brief Trailer declaration.
 */

namespace logistics {

/**
 * @class Trailer
 * @brief Detachable cargo container pulled by a truck.
 */
class Trailer {
    public:
    /**
     * @brief Creates an unattached trailer.
     * @throws InvalidVehicleException when an identifier is empty or a measure is invalid.
     */
    Trailer(std::string id, std::string plateNumber, double capacityKg, double volumeM3,
            bool refrigerated);

    /// @brief Returns the trailer identifier.
    const std::string& Id() const { return id_; }

    /// @brief Returns the plate number.
    const std::string& PlateNumber() const { return plateNumber_; }

    /// @brief Returns the payload limit.
    double CapacityKg() const { return capacityKg_; }

    /// @brief Returns the volume limit.
    double VolumeM3() const { return volumeM3_; }

    /// @brief Checks whether the trailer is refrigerated.
    bool IsRefrigerated() const { return refrigerated_; }

    /// @brief Returns the attached vehicle identifier, empty when detached.
    const std::string& AttachedVehicleId() const { return attachedVehicleId_; }

    /**
     * @brief Attaches the trailer to a vehicle.
     * @throws InvalidVehicleException when the vehicle identifier is empty or already attached.
     */
    void AttachTo(const std::string& vehicleId);

    /// @brief Detaches the trailer from its vehicle.
    void Detach();

    /// @brief Checks whether the trailer is attached.
    bool IsAttached() const { return !attachedVehicleId_.empty(); }

    /**
     * @brief Checks whether the trailer can carry a load.
     * @param weightKg cargo weight.
     * @param volumeM3 cargo volume.
     */
    bool CanCarry(double weightKg, double volumeM3) const;

    private:
    std::string id_;
    std::string plateNumber_;
    double capacityKg_;
    double volumeM3_;
    bool refrigerated_;
    std::string attachedVehicleId_;
};

}  // namespace logistics
