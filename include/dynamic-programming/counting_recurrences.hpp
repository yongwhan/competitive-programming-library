// SPDX-License-Identifier: MIT
#ifndef CP_COUNTING_RECURRENCES_HPP
#define CP_COUNTING_RECURRENCES_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace cp {

// Positive denominations are distinct. Each denomination may be used repeatedly.
// An ordered count distinguishes different sequences of denominations.
template<std::uint32_t Mod>
std::uint32_t coin_sum_count(std::size_t target, std::vector<std::size_t> coins, bool ordered) {
    static_assert(Mod > 0);
    std::sort(coins.begin(), coins.end());
    std::vector<std::uint32_t> ways(target + 1);
    ways[0] = 1 % Mod;
    const auto add = [&](std::size_t sum, std::size_t coin) {
        const auto count = std::uint64_t{ways[sum]} + ways[sum - coin];
        ways[sum] = static_cast<std::uint32_t>(count >= Mod ? count - Mod : count);
    };
    if (ordered) {
        for (std::size_t sum = 1; sum <= target; ++sum) {
            for (auto coin : coins) {
                if (coin > sum) break;
                if (coin > 0) add(sum, coin);
            }
        }
    } else {
        for (auto coin : coins) {
            if (coin == 0) continue;
            for (auto sum = coin; sum <= target; ++sum) add(sum, coin);
        }
    }
    return ways.back();
}

// Prescribed positions contain [1, alphabet]. Zero denotes an unknown value.
template<std::uint32_t Mod>
std::uint32_t adjacent_difference_one_count(const std::vector<int>& description, int alphabet) {
    static_assert(Mod > 0);
    if (description.empty()) return 1 % Mod;
    std::vector<std::uint32_t> ways(alphabet + 2), next(alphabet + 2);
    const int first = description.front();
    for (int value = 1; value <= alphabet; ++value) {
        if (first == 0 || value == first) ways[value] = 1 % Mod;
    }
    for (std::size_t i = 1; i < description.size(); ++i) {
        const int fixed = description[i];
        const int lo = fixed == 0 ? 1 : fixed;
        const int hi = fixed == 0 ? alphabet : fixed;
        std::fill(next.begin(), next.end(), 0);
        for (int value = lo; value <= hi; ++value) {
            next[value] = (std::uint64_t{ways[value - 1]} + ways[value] + ways[value + 1]) % Mod;
        }
        ways.swap(next);
    }
    std::uint64_t result = 0;
    for (const auto ways_ending_here : ways) result += ways_ending_here;
    return result % Mod;
}

// Rectangle partitions into axis-aligned integer rectangles, for width two.
template<std::uint32_t Mod>
std::vector<std::uint32_t> two_column_tower_counts(std::size_t maximum_height) {
    static_assert(Mod > 0);
    std::vector<std::uint32_t> result(maximum_height + 1, 1 % Mod);
    std::uint64_t split = 1 % Mod, joined = 1 % Mod;
    for (std::size_t height = 1; height <= maximum_height; ++height) {
        result[height] = (split + joined) % Mod;
        const auto next_split = (4 * split + joined) % Mod;
        joined = (split + 2 * joined) % Mod;
        split = next_split;
    }
    return result;
}

}  // namespace cp
#endif
