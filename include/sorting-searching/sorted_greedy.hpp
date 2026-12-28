// SPDX-License-Identifier: MIT
#ifndef CP_SORTED_GREEDY_HPP
#define CP_SORTED_GREEDY_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace cp {

inline std::size_t distinct_number_count(std::vector<std::int64_t> values) {
    std::sort(values.begin(), values.end());
    return std::unique(values.begin(), values.end()) - values.begin();
}

// Maximum one-to-one matches between values differing by at most tolerance.
inline std::size_t match_with_tolerance(std::vector<std::int64_t> desired,
                                        std::vector<std::int64_t> available,
                                        std::int64_t tolerance) {
    std::sort(desired.begin(), desired.end());
    std::sort(available.begin(), available.end());
    std::size_t i = 0, j = 0, matches = 0;
    while (i < desired.size() && j < available.size()) {
        const auto difference = desired[i] - available[j];
        if (difference > tolerance) ++j;
        else if (difference < -tolerance) ++i;
        else {
            ++matches;
            ++i;
            ++j;
        }
    }
    return matches;
}

// Pack at most two nonnegative weights per group. Each weight fits alone.
inline std::size_t minimum_pair_groups(std::vector<std::int64_t> weights, std::int64_t capacity) {
    std::sort(weights.begin(), weights.end());
    std::size_t left = 0, right = weights.size(), groups = 0;
    while (left < right) {
        --right;
        if (left < right && weights[left] <= capacity - weights[right]) ++left;
        ++groups;
    }
    return groups;
}

inline std::int64_t minimum_absolute_deviation(std::vector<std::int64_t> values) {
    if (values.empty()) return 0;
    std::sort(values.begin(), values.end());
    const auto median = values[values.size() / 2];
    std::int64_t cost = 0;
    for (const auto value : values) cost += value < median ? median - value : value - median;
    return cost;
}

// Smallest positive sum missing from the subsets of positive coins.
inline std::int64_t smallest_missing_subset_sum(std::vector<std::int64_t> coins) {
    std::sort(coins.begin(), coins.end());
    std::int64_t missing = 1;
    for (const auto coin : coins) {
        if (coin > missing) break;
        missing += coin;
    }
    return missing;
}

// Insert values in order onto a strictly larger top, or start a new tower.
inline std::size_t minimum_decreasing_towers(const std::vector<std::int64_t>& values) {
    std::vector<std::int64_t> tops;
    for (auto value : values) {
        const auto next = std::upper_bound(tops.begin(), tops.end(), value);
        if (next == tops.end()) tops.push_back(value);
        else *next = value;
    }
    return tops.size();
}

// Count nonempty indexed subsequences whose selected values are all different.
template<std::uint32_t Mod>
std::uint32_t distinct_value_subsequence_count(std::vector<std::int64_t> values) {
    static_assert(Mod > 0);
    std::sort(values.begin(), values.end());
    std::uint64_t count = 1 % Mod;
    for (std::size_t begin = 0; begin < values.size();) {
        auto end = begin + 1;
        while (end < values.size() && values[end] == values[begin]) ++end;
        const auto choices = ((end - begin) % Mod + std::uint64_t{1}) % Mod;
        count = count * choices % Mod;
        begin = end;
    }
    return (count + Mod - 1) % Mod;
}

}  // namespace cp
#endif
