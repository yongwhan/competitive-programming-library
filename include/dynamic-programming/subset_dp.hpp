// SPDX-License-Identifier: MIT
#ifndef CP_SUBSET_DP_HPP
#define CP_SUBSET_DP_HPP

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <utility>
#include <vector>

namespace cp {

// Return which sums through target are possible using each indexed item at most once.
inline std::vector<unsigned char> subset_sum_reachable(std::size_t target,
                                                       const std::vector<std::size_t>& weights) {
    std::vector<unsigned char> possible(target + 1);
    possible[0] = 1;
    auto largest = std::size_t{0};
    for (auto weight : weights) {
        if (weight > target) continue;
        largest += std::min(target - largest, weight);
        for (auto sum = largest + 1; sum-- > weight;) possible[sum] |= possible[sum - weight];
    }
    return possible;
}

// Count indexed subsets of the given exact weight, including empty at weight zero.
template<std::uint32_t Mod>
std::uint32_t subset_sum_count(std::size_t target, const std::vector<std::size_t>& weights) {
    static_assert(Mod > 0);
    std::vector<std::uint32_t> ways(target + 1);
    ways[0] = 1 % Mod;
    auto largest = std::size_t{0};
    for (auto weight : weights) {
        if (weight > target) continue;
        largest += std::min(target - largest, weight);
        for (auto sum = largest + 1; sum-- > weight;) {
            const auto count = std::uint64_t{ways[sum]} + ways[sum - weight];
            ways[sum] = static_cast<std::uint32_t>(count >= Mod ? count - Mod : count);
        }
    }
    return ways.back();
}

// Minimum number of bins required for at most 20 items of nonnegative weight.
inline int minimum_subset_bins(const std::vector<std::int64_t>& weights, std::int64_t capacity) {
    assert(weights.size() <= 20 && capacity >= 0);
    for (auto weight : weights) {
        if (weight < 0 || weight > capacity) return -1;
    }
    if (weights.empty()) return 0;
    using State = std::pair<int, std::int64_t>;
    const std::size_t size = std::size_t{1} << weights.size();
    std::vector<State> best(size, {static_cast<int>(weights.size()) + 1, 0});
    best[0] = {1, 0};
    for (std::size_t mask = 1; mask < size; ++mask) {
        for (std::size_t i = 0; i < weights.size(); ++i) {
            const auto bit = std::size_t{1} << i;
            if (!(mask & bit)) continue;
            auto next = best[mask ^ bit];
            if (weights[i] <= capacity - next.second) next.second += weights[i];
            else next = {next.first + 1, weights[i]};
            best[mask] = std::min(best[mask], next);
        }
    }
    return best.back().first;
}

}  // namespace cp
#endif
