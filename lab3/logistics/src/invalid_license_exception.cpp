#include "logistics/invalid_license_exception.hpp"

namespace logistics {

InvalidLicenseException::InvalidLicenseException(const std::string& message) : TransportException(message) {}

}  // namespace logistics
