#include "logistics/invalid_tariff_exception.hpp"

namespace logistics {

InvalidTariffException::InvalidTariffException(const std::string& message) : TransportException(message) {}

}  // namespace logistics
