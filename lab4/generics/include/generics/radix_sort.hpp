#pragma once

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cmath>
#include <functional>
#include <iterator>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

namespace generics {
namespace detail {

constexpr std::size_t kDigitBits = 8;
constexpr std::size_t kRadix = 1u << kDigitBits;
using Order = std::vector<std::size_t>;

// Flipping the highest bit puts negative integers before nonnegative ones.
template <class Number, std::enable_if_t<std::is_integral_v<Number>, int> = 0>
auto Encode(Number value) {
    if constexpr (std::is_same_v<Number, bool>) {
        return static_cast<unsigned char>(value);
    } else {
        using Unsigned = std::make_unsigned_t<Number>;
        auto bits = static_cast<Unsigned>(value);
        if constexpr (std::is_signed_v<Number>) {
            bits ^= Unsigned{1} << std::numeric_limits<Number>::digits;
        }
        return bits;
    }
}

template <class Real, std::enable_if_t<std::is_floating_point_v<Real>, int> = 0>
auto Encode(Real value) {
    using Bits = std::conditional_t<sizeof(Real) == sizeof(std::uint32_t), std::uint32_t, std::uint64_t>;
    static_assert(std::numeric_limits<Real>::is_iec559 && sizeof(Real) == sizeof(Bits),
                  "Use a custom key for non-IEEE or extended precision types");
    if (std::isnan(value)) {
        throw std::invalid_argument("NaN has no numeric order");
    }
    constexpr Bits sign = Bits{1} << (std::numeric_limits<Bits>::digits - 1);
    Bits bits = 0;
    // Keep both representations of zero in the same bucket.
    if (value != 0) {
        std::memcpy(&bits, &value, sizeof(value));
    }
    return (bits & sign) ? ~bits : bits ^ sign;
}

inline std::string Encode(std::string_view text) {
    return std::string(text);
}

// Stable counting pass over indices. Each offset advances in input order.
template <class Digit>
void Distribute(Order& order, Order& next, Digit digit) {
    std::array<std::size_t, kRadix + 1> offsets{};
    for (auto index : order) {
        ++offsets[digit(index)];
    }
    std::exclusive_scan(offsets.begin(), offsets.end(), offsets.begin(), std::size_t{0});
    for (auto index : order) {
        next[offsets[digit(index)]++] = index;
    }
    order.swap(next);
}

template <class Unsigned>
void SortKeys(const std::vector<Unsigned>& keys, Order& order) {
    Order next(order.size());
    for (std::size_t shift = 0; shift < std::numeric_limits<Unsigned>::digits; shift += kDigitBits) {
        Distribute(order, next, [&](std::size_t index) {
            return (keys[index] >> shift) & (kRadix - 1);
        });
    }
}

inline void SortKeys(const std::vector<std::string>& keys, Order& order) {
    Order next(order.size());
    std::size_t width = 0;
    for (const auto& text : keys) {
        width = std::max(width, text.size());
    }
    for (auto position = width; position > 0; --position) {
        Distribute(order, next, [&](std::size_t index) {
            const auto& text = keys[index];
            // Reserve zero for a missing byte, so even embedded NUL sorts after it.
            return position > text.size() ? 0 : 1 + static_cast<unsigned char>(text[position - 1]);
        });
    }
}

}  // namespace detail

/// Stable LSD radix sort by a numeric or string key, including a pointer to a data member.
template <class Range, class Projection>
void RadixSort(Range& values, Projection project) {
    using Value = typename std::iterator_traits<decltype(std::begin(values))>::value_type;
    using Key = decltype(detail::Encode(std::invoke(project, std::declval<const Value&>())));
    std::vector<Key> keys;
    keys.reserve(std::size(values));
    for (const Value& value : values) {
        keys.push_back(detail::Encode(std::invoke(project, value)));
    }

    detail::Order order(keys.size());
    std::iota(order.begin(), order.end(), std::size_t{0});
    detail::SortKeys(keys, order);

    std::vector<Value> sorted;
    sorted.reserve(order.size());
    for (auto index : order) {
        sorted.push_back(std::move(values[index]));
    }
    std::move(sorted.begin(), sorted.end(), std::begin(values));
}

template <class Range>
void RadixSort(Range& values) {
    RadixSort(values, [](const auto& value) -> const auto& { return value; });
}

}  // namespace generics
