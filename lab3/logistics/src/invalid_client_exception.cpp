#include "logistics/invalid_client_exception.hpp"

namespace logistics {

InvalidClientException::InvalidClientException(const std::string& message) : TransportException(message) {}

}  // namespace logistics
