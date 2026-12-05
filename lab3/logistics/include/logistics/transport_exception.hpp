#pragma once

#include <stdexcept>
#include <string>

namespace logistics {

/// @brief Base class for every domain error raised by the model.
class TransportException : public std::runtime_error {
    public:
    explicit TransportException(const std::string& message);
};

}  // namespace logistics
