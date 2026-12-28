// SPDX-License-Identifier: MIT
#ifndef CP_SUM_WITNESSES_HPP
#define CP_SUM_WITNESSES_HPP

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <utility>
#include <vector>

namespace cp {

namespace sum_witness_detail {

using IndexedValue = std::pair<std::int64_t, std::size_t>;

inline std::vector<IndexedValue> sorted_indexed(const std::vector<std::int64_t>& values) {
    std::vector<IndexedValue> indexed;
    indexed.reserve(values.size());
    for (std::size_t i = 0; i < values.size(); ++i) indexed.emplace_back(values[i], i);
    std::sort(indexed.begin(), indexed.end());
    return indexed;
}

inline std::optional<std::array<std::size_t, 2>> pair_in_suffix(
    const std::vector<IndexedValue>& values, std::size_t left, std::int64_t target) {
    auto right = values.size();
    while (right - left >= 2) {
        const auto total = values[left].first + values[right - 1].first;
        if (total == target) return std::array<std::size_t, 2>{values[left].second, values[right - 1].second};
        if (total < target) ++left;
        else --right;
    }
    return std::nullopt;
}

}  // namespace sum_witness_detail

// Return original zero-based indices of a witness using different positions.
inline std::optional<std::array<std::size_t, 2>> two_sum_indices(
    const std::vector<std::int64_t>& values, std::int64_t target) {
    return sum_witness_detail::pair_in_suffix(sum_witness_detail::sorted_indexed(values), 0, target);
}

inline std::optional<std::array<std::size_t, 3>> three_sum_indices(
    const std::vector<std::int64_t>& values, std::int64_t target) {
    const auto ordered = sum_witness_detail::sorted_indexed(values);
    for (std::size_t i = 0; i + 2 < ordered.size(); ++i) {
        const auto pair = sum_witness_detail::pair_in_suffix(ordered, i + 1, target - ordered[i].first);
        if (pair) return std::array<std::size_t, 3>{ordered[i].second, (*pair)[0], (*pair)[1]};
    }
    return std::nullopt;
}

inline std::optional<std::array<std::size_t, 4>> four_sum_indices(
    const std::vector<std::int64_t>& values, std::int64_t target) {
    if (values.size() < 4) return std::nullopt;
    struct Pair {
        std::int64_t sum;
        std::size_t low, high;
    };
    std::vector<Pair> pairs;
    pairs.reserve(values.size() * (values.size() - 1) / 2);
    for (std::size_t high = 1; high + 2 < values.size(); ++high) {
        for (std::size_t low = 0; low < high; ++low) pairs.push_back({values[low] + values[high], low, high});
    }
    std::sort(pairs.begin(), pairs.end(), [](const Pair& a, const Pair& b) {
        return a.sum != b.sum ? a.sum < b.sum : a.high < b.high;
    });
    for (std::size_t third = 2; third + 1 < values.size(); ++third) {
        for (auto fourth = third + 1; fourth < values.size(); ++fourth) {
            const auto needed = target - values[third] - values[fourth];
            const auto other = std::lower_bound(pairs.begin(), pairs.end(), needed,
                                                [](const Pair& p, std::int64_t sum) { return p.sum < sum; });
            if (other != pairs.end() && other->sum == needed && other->high < third) {
                return std::array<std::size_t, 4>{other->low, other->high, third, fourth};
            }
        }
    }
    return std::nullopt;
}

}  // namespace cp
#endif
