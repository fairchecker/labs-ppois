#pragma once

#include <iterator>

namespace generics {

/// Non-owning pair of bidirectional iterators with STL forward and reverse access.
template <class Iterator>
class IteratorRange {
public:
    using iterator = Iterator;
    using const_iterator = typename Iterator::const_type;
    using reverse_iterator = std::reverse_iterator<iterator>;
    using const_reverse_iterator = std::reverse_iterator<const_iterator>;

    IteratorRange(iterator first, iterator last) : first_(first), last_(last) {}

    iterator begin() const { return first_; }
    iterator end() const { return last_; }
    const_iterator cbegin() const { return first_; }
    const_iterator cend() const { return last_; }
    reverse_iterator rbegin() const { return reverse_iterator(end()); }
    reverse_iterator rend() const { return reverse_iterator(begin()); }
    const_reverse_iterator crbegin() const { return const_reverse_iterator(cend()); }
    const_reverse_iterator crend() const { return const_reverse_iterator(cbegin()); }

private:
    iterator first_;
    iterator last_;
};

}  // namespace generics
