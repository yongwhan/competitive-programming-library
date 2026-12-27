// SPDX-License-Identifier: MIT
#ifndef CP_DIVIDE_CONQUER_DP_HPP
#define CP_DIVIDE_CONQUER_DP_HPP

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <optional>
#include <utility>
#include <vector>

namespace cp {
namespace detail {

// Fill rows whose leftmost minimizing columns are nondecreasing.
// Bounds provides inclusive feasible columns for one row.
template<class T, class Bounds, class Score>
void monotone_minimum_rows(std::vector<T>& result, std::size_t begin, std::size_t end,
                           std::size_t first, std::size_t last, Bounds bounds, Score score) {
    const auto solve = [&](const auto& self, std::size_t low, std::size_t high,
                           std::size_t opt_low, std::size_t opt_high) -> void {
        if (low == high) {
            return;
        }
        const auto row = low + (high - low) / 2;
        const auto range = bounds(row);
        const auto lower = std::max(opt_low, range.first);
        const auto upper = std::min(opt_high, range.second);
        assert(lower <= upper);
        auto best = lower;
        T value = score(row, lower);
        for (auto col = lower; col < upper;) {
            ++col;
            const T candidate = score(row, col);
            if (candidate < value) {
                best = col;
                value = candidate;
            }
        }
        result[row] = value;
        self(self, low, row, opt_low, best);
        self(self, row + 1, high, best, opt_high);
    };
    solve(solve, begin, end, first, last);
}

}  // namespace detail

// Partition [0, size) into exactly groups nonempty intervals.
// Requires monotone leftmost optimal splits within each DP row.
template<class T, class Cost>
std::optional<T> monotone_partition_cost(std::size_t size, std::size_t groups, Cost cost) {
    if (groups > size || (groups == 0 && size != 0)) {
        return std::nullopt;
    }
    if (groups == 0) {
        return T{};
    }
    std::vector<T> previous(size + 1), current(size + 1);
    for (std::size_t end = 1; end <= size - groups + 1; ++end) {
        previous[end] = cost(0, end);
    }
    for (std::size_t layer = 2; layer <= groups; ++layer) {
        const auto limit = size - (groups - layer);
        detail::monotone_minimum_rows(
            current, layer, limit + 1, layer - 1, limit - 1,
            [layer](std::size_t end) { return std::pair{layer - 1, end - 1}; },
            [&](std::size_t end, std::size_t split) {
                return previous[split] + cost(split, end);
            });
        previous.swap(current);
    }
    return previous[size];
}

}  // namespace cp
#endif
