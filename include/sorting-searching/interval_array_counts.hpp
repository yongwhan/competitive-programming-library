// SPDX-License-Identifier: MIT
#ifndef CP_INTERVAL_ARRAY_COUNTS_HPP
#define CP_INTERVAL_ARRAY_COUNTS_HPP

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <string>
#include <utility>
#include <vector>

namespace cp {
namespace interval_array_detail {

inline std::vector<std::size_t> previous_occurrences(const std::vector<int>& values) {
    const auto n = values.size();
    std::vector<std::size_t> order(n), previous(n, n);
    std::iota(order.begin(), order.end(), std::size_t{0});
    std::sort(order.begin(), order.end(), [&](auto a, auto b) {
        return values[a] != values[b] ? values[a] < values[b] : a < b;
    });
    for (std::size_t i = 1; i < n; ++i) {
        if (values[order[i - 1]] == values[order[i]]) previous[order[i]] = order[i - 1];
    }
    return previous;
}

}  // namespace interval_array_detail

// Sum the number of distinct values over all nonempty subarrays.
inline std::uint64_t distinct_subarray_value_sum(const std::vector<int>& values) {
    const auto n = values.size();
    const auto previous = interval_array_detail::previous_occurrences(values);
    std::uint64_t result = 0;
    for (std::size_t i = 0; i < n; ++i) {
        const auto start_choices = previous[i] == n ? i + 1 : i - previous[i];
        result += std::uint64_t{start_choices} * (n - i);
    }
    return result;
}

template<std::uint32_t Mod>
std::uint32_t distinct_segment_partition_count(const std::vector<int>& values) {
    static_assert(Mod > 0);
    const auto n = values.size();
    const auto previous = interval_array_detail::previous_occurrences(values);
    std::vector<std::uint32_t> prefix(n + 2);
    prefix[1] = 1 % Mod;
    std::uint32_t ways = prefix[1];
    std::size_t left = 0;
    for (std::size_t i = 0; i < n; ++i) {
        if (previous[i] != n) left = std::max(left, previous[i] + 1);
        ways = static_cast<std::uint32_t>((std::uint64_t{prefix[i + 1]} + Mod - prefix[left]) % Mod);
        prefix[i + 2] = static_cast<std::uint32_t>((std::uint64_t{prefix[i + 1]} + ways) % Mod);
    }
    return ways;
}

// The values are nonnegative and individually at most limit.
inline std::size_t minimum_circular_sum_segments(const std::vector<int>& values, std::uint64_t limit) {
    const auto n = values.size();
    if (n == 0) return 0;
    const auto end = 2 * n;
    std::vector<std::vector<std::size_t>> jumps(1, std::vector<std::size_t>(end + 1, end));
    std::size_t right = 0;
    std::uint64_t sum = 0;
    for (std::size_t left = 0; left < end; ++left) {
        assert(values[left % n] >= 0 && static_cast<std::uint64_t>(values[left % n]) <= limit);
        while (right < end && static_cast<std::uint64_t>(values[right % n]) <= limit - sum) {
            sum += values[right++ % n];
        }
        jumps[0][left] = right;
        sum -= values[left % n];
    }
    for (std::size_t step = 2; step <= n; step *= 2) {
        const auto& previous = jumps.back();
        std::vector<std::size_t> next(end + 1);
        for (std::size_t i = 0; i <= end; ++i) next[i] = previous[previous[i]];
        jumps.push_back(std::move(next));
    }
    auto best = n;
    for (std::size_t start = 0; start < n; ++start) {
        auto position = start;
        std::size_t used = 0;
        for (auto level = jumps.size(); level-- > 0;) {
            const auto next = jumps[level][position];
            if (next < start + n) {
                position = next;
                used += std::size_t{1} << level;
            }
        }
        best = std::min(best, used + 1);
    }
    return best;
}

inline std::int64_t largest_histogram_rectangle(const std::vector<std::int64_t>& heights) {
    std::vector<std::pair<std::size_t, std::int64_t>> active;
    active.reserve(heights.size());
    std::int64_t best = 0;
    for (std::size_t i = 0; i <= heights.size(); ++i) {
        const auto height = i == heights.size() ? 0 : heights[i];
        auto start = i;
        while (!active.empty() && active.back().second >= height) {
            const auto [left, prior_height] = active.back();
            active.pop_back();
            best = std::max(best, prior_height * static_cast<std::int64_t>(i - left));
            start = left;
        }
        active.emplace_back(start, height);
    }
    return best;
}

inline std::int64_t largest_clear_grid_rectangle(const std::vector<std::string>& grid, char clear) {
    if (grid.empty()) return 0;
    std::vector<std::int64_t> heights(grid.front().size());
    std::int64_t best = 0;
    for (const auto& row : grid) {
        for (std::size_t col = 0; col < heights.size(); ++col) {
            heights[col] = row[col] == clear ? heights[col] + 1 : 0;
        }
        best = std::max(best, largest_histogram_rectangle(heights));
    }
    return best;
}

}  // namespace cp
#endif
