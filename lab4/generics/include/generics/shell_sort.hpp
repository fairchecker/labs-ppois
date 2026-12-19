#pragma once

#include <functional>
#include <iterator>
#include <utility>

namespace generics {

/// Sort a random-access range in place by gapped insertion, ending with gap 1.
template <class Range, class Compare = std::less<>>
void ShellSort(Range& values, Compare before = {}) {
    using Value = typename std::iterator_traits<decltype(std::begin(values))>::value_type;
    const auto count = std::size(values);
    for (auto gap = count / 2; gap > 0; gap /= 2) {
        for (auto index = gap; index < count; ++index) {
            Value current = std::move(values[index]);
            auto hole = index;
            while (hole >= gap && before(current, values[hole - gap])) {
                values[hole] = std::move(values[hole - gap]);
                hole -= gap;
            }
            values[hole] = std::move(current);
        }
    }
}

}  // namespace generics
