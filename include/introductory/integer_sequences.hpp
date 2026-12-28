// SPDX-License-Identifier: MIT
#ifndef CP_INTRODUCTORY_INTEGER_SEQUENCES_HPP
#define CP_INTRODUCTORY_INTEGER_SEQUENCES_HPP

#include <algorithm>
#include <cassert>
#include <cstdint>
#include <string>
#include <vector>

namespace cp {

// Preconditions: the trajectory reaches 1 and 3*n+1 fits whenever evaluated.
template<class Visit>
void for_each_collatz_value(std::uint64_t n, Visit visit) {
    assert(n > 0);
    for (;;) {
        visit(n);
        if (n == 1) break;
        n = n % 2 == 0 ? n / 2 : 3 * n + 1;
    }
}

// values contains 1..n with exactly one omission.
inline std::uint64_t missing_positive_integer(std::uint64_t n,
                                              const std::vector<std::uint64_t>& values) {
    for (std::uint64_t i = 1; i <= values.size(); ++i) n ^= i ^ values[i - 1];
    return n;
}

inline std::int64_t minimum_nondecreasing_increments(const std::vector<std::int64_t>& values) {
    if (values.empty()) return 0;
    auto high = values.front();
    std::int64_t total = 0;
    for (auto value : values) {
        high = std::max(high, value);
        total += high - value;
    }
    return total;
}

// One-based row and column, with the number spiral starting at (1,1).
inline std::uint64_t number_spiral_value(std::uint64_t row, std::uint64_t col) {
    const auto side = std::max(row, col);
    if (side % 2 != 0) std::swap(row, col);
    const auto previous = (side - 1) * (side - 1);
    return col == side ? previous + row : side * side - col + 1;
}

inline std::uint64_t factorial_trailing_zeroes(std::uint64_t n) {
    std::uint64_t result = 0;
    while (n > 0) {
        n /= 5;
        result += n;
    }
    return result;
}

// Each move removes (1,2) or (2,1) coins.
inline bool can_empty_coin_piles(std::uint64_t a, std::uint64_t b) {
    const auto small = std::min(a, b), large = std::max(a, b);
    return large - small <= small && (a % 3 + b % 3) % 3 == 0;
}

// Index into 123456789101112... using one-based decimal digit positions.
inline char concatenated_positive_digit(std::uint64_t index) {
    assert(index > 0);
    auto offset = index - 1;
    std::uint64_t first = 1;
    std::uint64_t width = 1;
    while (offset / width >= 9 * first) {
        offset -= 9 * first * width;
        first *= 10;
        ++width;
    }
    const auto number = std::to_string(first + offset / width);
    return number[offset % width];
}

}  // namespace cp
#endif
