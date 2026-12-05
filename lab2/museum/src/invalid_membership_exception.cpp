#include "museum/invalid_membership_exception.hpp"

namespace museum {

InvalidMembershipException::InvalidMembershipException(const std::string& message) : MuseumException(message) {}

}  // namespace museum
