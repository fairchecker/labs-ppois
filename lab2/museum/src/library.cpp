#include "museum/library.hpp"

#include <algorithm>
#include <utility>

#include "museum/book.hpp"
#include "museum/condition_report.hpp"
#include "museum/constants.hpp"
#include "museum/exceptions.hpp"
#include "museum/exhibit.hpp"
#include "museum/publication.hpp"
#include "museum/research_project.hpp"
#include "museum/researcher.hpp"
#include "museum/restoration_lab.hpp"

namespace museum {

Library::Library(int capacity) : capacity_(capacity) {
    if (capacity_ <= 0) {
        throw LibraryException("library capacity must be positive");
    }
}

bool Library::AddBook(const Book& book) {
    if (books_.size() >= static_cast<std::size_t>(capacity_)) {
        return false;
    }
    const bool duplicate = std::any_of(books_.begin(), books_.end(), [&book](const Book& stored) {
        return stored.Isbn() == book.Isbn();
    });
    if (duplicate) {
        return false;
    }
    books_.push_back(book);
    return true;
}

bool Library::LendBook(const std::string& isbn) {
    for (Book& book : books_) {
        if (book.Isbn() == isbn) {
            return book.Borrow();
        }
    }
    throw LibraryException("unknown book isbn: " + isbn);
}

bool Library::ReturnBook(const std::string& isbn) {
    for (Book& book : books_) {
        if (book.Isbn() == isbn) {
            return book.Return();
        }
    }
    throw LibraryException("unknown book isbn: " + isbn);
}

std::size_t Library::AvailableCount() const {
    return static_cast<std::size_t>(std::count_if(
        books_.begin(), books_.end(), [](const Book& book) { return book.IsAvailable(); }));
}

}  // namespace museum
