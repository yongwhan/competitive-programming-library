// SPDX-License-Identifier: MIT
#ifndef CP_INTERVAL_CONTAINMENT_HPP
#define CP_INTERVAL_CONTAINMENT_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <utility>
#include <vector>

#include "data-structures/fenwick_tree.hpp"

namespace cp {

struct IntervalContainmentCounts {
    std::vector<std::int64_t> contains;
    std::vector<std::int64_t> contained_by;
};

// Closed intervals in input order. Equal intervals contain each other.
inline IntervalContainmentCounts count_interval_containments(
    const std::vector<std::pair<std::int64_t, std::int64_t>>& intervals) {
    const auto n = intervals.size();
    std::vector<std::size_t> order(n);
    std::vector<std::int64_t> ends;
    ends.reserve(n);
    for (const auto& interval : intervals) ends.push_back(interval.second);
    std::sort(ends.begin(), ends.end());
    ends.erase(std::unique(ends.begin(), ends.end()), ends.end());
    std::iota(order.begin(), order.end(), std::size_t{0});
    std::sort(order.begin(), order.end(), [&](std::size_t i, std::size_t j) {
        const auto [a, b] = intervals[i];
        const auto [c, d] = intervals[j];
        return a != c ? a < c : b > d;
    });

    IntervalContainmentCounts result{std::vector<std::int64_t>(n), std::vector<std::int64_t>(n)};
    FenwickTree earlier(ends.size()), later(ends.size());
    for (const auto& interval : intervals) {
        const auto rank = std::lower_bound(ends.begin(), ends.end(), interval.second) - ends.begin();
        later.add(rank, 1);
    }
    for (std::size_t begin = 0; begin < n;) {
        std::size_t end = begin + 1;
        const auto interval = intervals[order[begin]];
        while (end < n && intervals[order[end]] == interval) ++end;
        const auto copies = static_cast<std::int64_t>(end - begin);
        const auto rank = std::lower_bound(ends.begin(), ends.end(), interval.second) - ends.begin();
        later.add(rank, -copies);
        const auto contains = later.prefix_sum(rank + 1) + copies - 1;
        const auto contained_by = static_cast<std::int64_t>(begin) - earlier.prefix_sum(rank) + copies - 1;
        for (auto i = begin; i < end; ++i) {
            result.contains[order[i]] = contains;
            result.contained_by[order[i]] = contained_by;
        }
        earlier.add(rank, copies);
        begin = end;
    }
    return result;
}

}  // namespace cp
#endif
