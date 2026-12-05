#pragma once

#include <string>
#include <vector>

#include "logistics/constants.hpp"

#include "logistics/cargo.hpp"

/**
 * @file hazardous_cargo.hpp
 * @brief HazardousCargo declaration.
 */

namespace logistics {

/**
 * @class HazardousCargo
 * @brief Dangerous goods with a UN hazard class.
 */
class HazardousCargo : public Cargo {
    public:
    /**
     * @brief Creates hazardous cargo.
     * @throws InvalidCargoException for an out-of-range class or an empty UN number.
     */
    HazardousCargo(std::string id, std::string description, double weightKg, double volumeM3,
                   double declaredValue, std::string ownerId, int hazardClass, std::string unNumber,
                   bool requiresEscort);

    /// @brief Returns the UN hazard class in [1, 9].
    int HazardClass() const { return hazardClass_; }

    /// @brief Returns the United Nations substance number.
    const std::string& UnNumber() const { return unNumber_; }

    /// @brief Checks whether an escort vehicle is mandatory.
    bool RequiresEscort() const { return requiresEscort_; }

    /**
     * @brief Checks whether two hazardous cargos may travel together.
     * @param other cargo loaded into the same vehicle.
     */
    bool IsCompatibleWith(const HazardousCargo& other) const;

    /// @brief Returns the cargo category.
    std::string Category() const override { return "hazardous"; }

    private:
    int hazardClass_;
    std::string unNumber_;
    bool requiresEscort_;
};

}  // namespace logistics
