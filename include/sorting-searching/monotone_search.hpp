// SPDX-License-Identifier: MIT
#ifndef CP_MONOTONE_SEARCH_HPP
#define CP_MONOTONE_SEARCH_HPP

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <vector>

namespace cp {

namespace monotone_detail {

template<class Predicate>
std::int64_t first_true(std::int64_t low, std::int64_t high, Predicate feasible) {
    while (low < high) {
        const auto middle = low + (high - low) / 2;
        if (feasible(middle)) high = middle;
        else low = middle + 1;
    }
    return low;
}

}  // namespace monotone_detail

// Periodic machines start simultaneously, with positive periods.
inline std::int64_t minimum_production_time(const std::vector<std::int64_t>& periods,
                                            std::int64_t pieces) {
    assert(!periods.empty() && pieces >= 0);
    const auto high = *std::min_element(periods.begin(), periods.end()) * pieces;
    return monotone_detail::first_true(0, high, [&](std::int64_t time) {
        auto remaining = pieces;
        for (const auto period : periods) {
            const auto count = time / period;
            if (count >= remaining) return true;
            remaining -= count;
        }
        return false;
    });
}

// Split nonnegative values into exactly parts nonempty contiguous groups.
inline std::int64_t minimum_largest_partition_sum(const std::vector<std::int64_t>& values,
                                                  std::size_t parts) {
    assert(1 <= parts && parts <= values.size());
    const auto low = *std::max_element(values.begin(), values.end());
    const auto high = std::accumulate(values.begin(), values.end(), std::int64_t{0});
    return monotone_detail::first_true(low, high, [&](std::int64_t bound) {
        std::size_t groups = 1;
        std::int64_t sum = 0;
        for (const auto value : values) {
            if (sum > bound - value) {
                if (++groups > parts) return false;
                sum = value;
            } else {
                sum += value;
            }
        }
        return true;
    });
}

// For each value, the one-based index of a strictly smaller previous value, or zero.
inline std::vector<std::size_t> nearest_previous_smaller(const std::vector<std::int64_t>& values) {
    std::vector<std::size_t> result(values.size()), stack;
    for (std::size_t i = 0; i < values.size(); ++i) {
        while (!stack.empty() && values[stack.back()] >= values[i]) stack.pop_back();
        if (!stack.empty()) result[i] = stack.back() + 1;
        stack.push_back(i);
    }
    return result;
}

}  // namespace cp
#endif
