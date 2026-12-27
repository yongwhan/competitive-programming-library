// SPDX-License-Identifier: MIT
#ifndef CP_KNAPSACK_HPP
#define CP_KNAPSACK_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <vector>

namespace cp {

struct KnapsackItem {
    std::size_t weight;
    std::int64_t value;
};

// Maximum total value with weight at most the index. Each item is available once.
inline std::vector<std::int64_t> knapsack_01(
    std::size_t capacity, const std::vector<KnapsackItem>& items) {
    std::vector<std::int64_t> best(capacity + 1);
    for (const auto& item : items) {
        if (item.weight > capacity || item.value <= 0) {
            continue;
        }
        for (auto weight = capacity + 1; weight-- > item.weight;) {
            best[weight] = std::max(best[weight], best[weight - item.weight] + item.value);
        }
    }
    return best;
}

// Minimum coins for each exact sum. Unreachable entries use unreachable_coin_count.
inline constexpr auto unreachable_coin_count = std::numeric_limits<std::size_t>::max();

inline std::vector<std::size_t> minimum_coin_counts(
    std::size_t target, const std::vector<std::size_t>& denominations) {
    std::vector<std::size_t> best(target + 1, unreachable_coin_count);
    best[0] = 0;
    for (const auto coin : denominations) {
        if (coin == 0 || coin > target) {
            continue;
        }
        for (auto sum = coin; sum <= target; ++sum) {
            if (best[sum - coin] != unreachable_coin_count) {
                best[sum] = std::min(best[sum], best[sum - coin] + 1);
            }
        }
    }
    return best;
}

}  // namespace cp
#endif
