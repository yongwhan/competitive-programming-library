// SPDX-License-Identifier: MIT
#ifndef CP_DIGIT_DP_HPP
#define CP_DIGIT_DP_HPP

#include <algorithm>
#include <array>
#include <cstdint>
#include <string>
#include <vector>

namespace cp {

// Fewest steps down to zero when a step subtracts a nonzero decimal digit.
inline unsigned minimum_digit_subtractions(unsigned n) {
    std::vector<unsigned> steps(static_cast<std::size_t>(n) + 1);
    for (std::size_t value = 1; value < steps.size(); ++value) {
        steps[value] = static_cast<unsigned>(value);
        for (auto digits = value; digits > 0; digits /= 10) {
            auto digit = digits % 10;
            if (digit != 0) steps[value] = std::min(steps[value], steps[value - digit] + 1);
        }
    }
    return steps[n];
}

// Count integers in [0, bound] having no identical consecutive decimal digits.
inline std::uint64_t count_adjacent_distinct_digits(std::uint64_t bound) {
    constexpr int not_started = 10;
    using Counts = std::array<std::array<std::uint64_t, 11>, 2>;
    Counts states{};
    states[1][not_started] = 1;
    for (char c : std::to_string(bound)) {
        Counts next{};
        const int limit = c - '0';
        for (int tight = 0; tight <= 1; ++tight) {
            for (int previous = 0; previous <= not_started; ++previous) {
                const auto count = states[tight][previous];
                if (!count) continue;
                for (int digit = 0; digit <= (tight ? limit : 9); ++digit) {
                    if (digit == previous) continue;
                    const auto last = previous == not_started && digit == 0 ? not_started : digit;
                    next[tight && digit == limit][last] += count;
                }
            }
        }
        states = next;
    }
    std::uint64_t count = 0;
    for (const auto& row : states) {
        for (const auto value : row) count += value;
    }
    return count;
}

}  // namespace cp
#endif
