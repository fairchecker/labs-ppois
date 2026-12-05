#include "logistics/person.hpp"

#include <algorithm>
#include <utility>

#include "logistics/person.hpp"
#include "logistics/employee.hpp"
#include "logistics/driver.hpp"
#include "logistics/dispatcher.hpp"
#include "logistics/logistics_manager.hpp"
#include "logistics/warehouse_manager.hpp"
#include "logistics/mechanic.hpp"
#include "logistics/hr_manager.hpp"
#include "logistics/accountant.hpp"
#include "logistics/exceptions.hpp"

namespace logistics {

namespace {

bool ContainsEmailSign(const std::string& email) {
    return email.find('@') != std::string::npos;
}

}  // namespace

Person::Person(std::string id, std::string fullName, std::string phone, std::string email)
    : id_(std::move(id)),
      fullName_(std::move(fullName)),
      phone_(std::move(phone)),
      email_(std::move(email)) {
    if (id_.empty() || fullName_.empty()) {
        throw InvalidClientException("Person requires an identifier and a full name");
    }
    if (!email_.empty() && !ContainsEmailSign(email_)) {
        throw InvalidClientException("Person email must contain an at sign");
    }
}

std::string Person::Describe() const {
    return fullName_ + " (" + id_ + "), " + phone_ + ", " + email_;
}

bool Person::HasContactInfo() const { return !phone_.empty() && !email_.empty(); }

void Person::UpdateContact(std::string phone, std::string email) {
    if (email.empty() || !ContainsEmailSign(email)) {
        throw InvalidClientException("Updated email must contain an at sign");
    }
    phone_ = std::move(phone);
    email_ = std::move(email);
}

}  // namespace logistics
