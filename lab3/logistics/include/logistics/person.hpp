#pragma once

#include <string>
#include <vector>

#include "logistics/constants.hpp"

/**
 * @file person.hpp
 * @brief Person declaration.
 */

namespace logistics {

/**
 * @class Person
 * @brief Contact record shared by every employee.
 */
class Person {
    public:
    /**
     * @brief Creates a person.
     * @throws InvalidClientException when an identifier or name is empty.
     */
    Person(std::string id, std::string fullName, std::string phone, std::string email);

    /// @brief Virtual destructor for polymorphic personnel collections.
    virtual ~Person() = default;

    /// @brief Returns the person identifier.
    const std::string& Id() const { return id_; }

    /// @brief Returns the full name.
    const std::string& FullName() const { return fullName_; }

    /// @brief Returns the phone number.
    const std::string& Phone() const { return phone_; }

    /// @brief Returns the email address.
    const std::string& Email() const { return email_; }

    /**
     * @brief Builds a contact card.
     * @return "full name (id), phone, email".
     */
    std::string Describe() const;

    /// @brief Checks whether both phone and email are present.
    bool HasContactInfo() const;

    /**
     * @brief Replaces contact details.
     * @param phone new phone number.
     * @param email new email address.
     * @throws InvalidClientException when the email has no at sign.
     */
    void UpdateContact(std::string phone, std::string email);

    protected:
    std::string id_;
    std::string fullName_;
    std::string phone_;
    std::string email_;
};

}  // namespace logistics
