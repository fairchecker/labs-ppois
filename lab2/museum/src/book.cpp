#include "museum/book.hpp"

#include <algorithm>
#include <utility>

#include "museum/condition_report.hpp"
#include "museum/constants.hpp"
#include "museum/exceptions.hpp"
#include "museum/exhibit.hpp"
#include "museum/library.hpp"
#include "museum/publication.hpp"
#include "museum/research_project.hpp"
#include "museum/researcher.hpp"
#include "museum/restoration_lab.hpp"

namespace museum {

Book::Book(std::string title, std::string author, std::string isbn)
    : title_(std::move(title)), author_(std::move(author)), isbn_(std::move(isbn)) {
    if (title_.empty() || author_.empty() || isbn_.empty()) {
        throw LibraryException("book title, author and isbn must not be empty");
    }
}

bool Book::Borrow() {
    if (!available_) {
        return false;
    }
    available_ = false;
    return true;
}

bool Book::Return() {
    if (available_) {
        return false;
    }
    available_ = true;
    return true;
}

}  // namespace museum
