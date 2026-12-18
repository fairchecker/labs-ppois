#include <gtest/gtest.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <limits>
#include <memory>
#include <random>
#include <string>
#include <vector>

#include "generics/radix_sort.hpp"
#include "generics/shell_sort.hpp"
#include "generics/student.hpp"

namespace generics {
namespace {

template <class Range>
void CheckBoth(Range values) {
    auto expected = values;
    std::stable_sort(expected.begin(), expected.end());
    auto shell = values;
    ShellSort(shell);
    EXPECT_EQ(shell, expected);
    RadixSort(values);
    EXPECT_EQ(values, expected);
}

TEST(Sorting, EmptySingletonAndAlreadyOrdered) {
    CheckBoth(std::vector<int>{});
    CheckBoth(std::array<int, 1>{42});
    CheckBoth(std::vector<int>{-2, -2, 0, 7});
    CheckBoth(std::vector<bool>{true, false, true});
}

TEST(Sorting, RawArraysAndCustomComparator) {
    int numbers[]{3, -9, 0, 3, 5};
    ShellSort(numbers, std::greater<>{});
    EXPECT_TRUE(std::is_sorted(std::begin(numbers), std::end(numbers), std::greater<>{}));
    RadixSort(numbers);
    EXPECT_TRUE(std::is_sorted(std::begin(numbers), std::end(numbers)));
}

TEST(Sorting, FullIntegerRange) {
    using Limits = std::numeric_limits<long long>;
    CheckBoth(std::vector<long long>{Limits::max(), 256, -257, Limits::min(), -1, 0, 255, 1});
    CheckBoth(std::array<unsigned, 4>{0xffffffffu, 42, 0, 0x80000000u});
    CheckBoth(std::vector<signed char>{127, 0, -128, -1});
}

TEST(Sorting, RandomDataMatchesStandardAlgorithm) {
    std::mt19937 engine(714);
    std::uniform_int_distribution<int> sample(-100000, 100000);
    for (std::size_t count = 0; count <= 128; ++count) {
        std::vector<int> numbers(count);
        std::generate(numbers.begin(), numbers.end(), [&] { return sample(engine); });
        CheckBoth(numbers);
    }
}

TEST(Sorting, StringsWithEmptyPrefixesAndBinaryData) {
    CheckBoth(std::vector<std::string>{"rock", "a", "", "ab", "rocky", "aa", "a",
                                       std::string("a\0", 2), std::string(1, '\xff')});
}

TEST(Sorting, FloatingPointOrderAndSignedZero) {
    const auto infinity = std::numeric_limits<double>::infinity();
    CheckBoth(std::vector<double>{-0.25, infinity, -infinity, -1, 5.2, 0, -0.0});
    std::array<float, 4> numbers{1.0f, 0.0f, -0.0f, -4.0f};
    RadixSort(numbers);
    EXPECT_EQ(numbers.front(), -4.0f);
    EXPECT_FALSE(std::signbit(numbers[1]));
    EXPECT_TRUE(std::signbit(numbers[2]));
    EXPECT_EQ(numbers.back(), 1.0f);
}

TEST(Sorting, RejectsNaNBeforeReordering) {
    std::vector<double> values{42, std::numeric_limits<double>::quiet_NaN(), -5};
    EXPECT_THROW(RadixSort(values), std::invalid_argument);
    EXPECT_EQ(values.front(), 42);
    EXPECT_EQ(values.back(), -5);
}

TEST(Sorting, RecordsCanUseDifferentKeysAndRadixIsStable) {
    Student group[]{{"Ada", 8}, {"Bob", 4}, {"Max", 8}, {"Eve", 4}};
    RadixSort(group, &Student::score);
    EXPECT_EQ(group[0].name, "Bob");
    EXPECT_EQ(group[1].name, "Eve");
    EXPECT_EQ(group[2].name, "Ada");
    EXPECT_EQ(group[3].name, "Max");
    ShellSort(group, [](const Student& left, const Student& right) { return left.name < right.name; });
    EXPECT_EQ(group[0].name, "Ada");
    EXPECT_EQ(group[3].name, "Max");
    RadixSort(group, &Student::name);
    EXPECT_EQ(group[2].name, "Eve");
}

TEST(Sorting, MoveOnlyValues) {
    std::vector<std::unique_ptr<int>> numbers;
    numbers.push_back(std::make_unique<int>(-1));
    numbers.push_back(std::make_unique<int>(4));
    ShellSort(numbers, [](const auto& left, const auto& right) { return *left > *right; });
    EXPECT_EQ(*numbers.front(), 4);
    RadixSort(numbers, [](const auto& value) { return *value; });
    EXPECT_EQ(*numbers.front(), -1);
    EXPECT_EQ(*numbers.back(), 4);
}

}  // namespace
}  // namespace generics
