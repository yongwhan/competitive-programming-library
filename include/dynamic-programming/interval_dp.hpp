// SPDX-License-Identifier: MIT
#ifndef CP_INTERVAL_DP_HPP
#define CP_INTERVAL_DP_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <vector>

namespace cp {

// Guillotine cuts needed to partition an integer rectangle into squares.
inline int minimum_rectangle_square_cuts(int rows, int cols) {
    std::vector<std::vector<int>> best(rows + 1, std::vector<int>(cols + 1));
    for (int r = 1; r <= rows; ++r) {
        for (int c = 1; c <= cols; ++c) {
            if (r == c) continue;
            int cuts = r * c - 1;
            for (int split = 1; split <= r / 2; ++split) {
                cuts = std::min(cuts, 1 + best[split][c] + best[r - split][c]);
            }
            for (int split = 1; split <= c / 2; ++split) {
                cuts = std::min(cuts, 1 + best[r][split] + best[r][c - split]);
            }
            best[r][c] = cuts;
        }
    }
    return best[rows][cols];
}

// First player's score when both players optimize a game of taking either end.
inline std::int64_t optimal_end_removal_score(const std::vector<std::int64_t>& values) {
    auto lead = values;
    const auto n = values.size();
    if (n == 0) return 0;
    for (std::size_t length = 2; length <= n; ++length) {
        for (std::size_t left = 0; left + length <= n; ++left) {
            const auto right = left + length - 1;
            lead[left] = std::max(values[left] - lead[left + 1], values[right] - lead[left]);
        }
    }
    const auto total = std::accumulate(values.begin(), values.end(), std::int64_t{0});
    return (total + lead[0]) / 2;
}

struct WeightedClosedInterval {
    std::int64_t begin, end, reward;
};

// The chosen closed intervals must not share any point.
inline std::int64_t maximum_closed_interval_reward(std::vector<WeightedClosedInterval> intervals) {
    std::sort(intervals.begin(), intervals.end(), [](const auto& a, const auto& b) {
        return a.end < b.end;
    });
    std::vector<std::int64_t> ends, best(intervals.size() + 1);
    ends.reserve(intervals.size());
    for (const auto& interval : intervals) ends.push_back(interval.end);
    for (std::size_t i = 0; i < intervals.size(); ++i) {
        const auto& interval = intervals[i];
        const auto compatible = std::lower_bound(ends.begin(), ends.begin() + i, interval.begin);
        best[i + 1] = std::max(best[i], interval.reward + best[compatible - ends.begin()]);
    }
    return best.back();
}

}  // namespace cp
#endif
