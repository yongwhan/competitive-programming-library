// SPDX-License-Identifier: MIT
#ifndef CP_SLIDING_WINDOW_STATISTICS_HPP
#define CP_SLIDING_WINDOW_STATISTICS_HPP

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <set>
#include <utility>
#include <vector>

#include "data-structures/fenwick_tree.hpp"

namespace cp {
namespace window_stat_detail {

struct RankedValues {
    std::vector<std::int64_t> values;
    std::vector<std::size_t> ranks;
};

inline RankedValues compress(const std::vector<std::int64_t>& input) {
    RankedValues result{input, {}};
    auto& values = result.values;
    std::sort(values.begin(), values.end());
    values.erase(std::unique(values.begin(), values.end()), values.end());
    result.ranks.reserve(input.size());
    for (const auto value : input) {
        result.ranks.push_back(std::lower_bound(values.begin(), values.end(), value) - values.begin());
    }
    return result;
}

template<class Value, class Add, class Remove, class Observe>
void slide(const std::vector<Value>& values, std::size_t width, Add add, Remove remove, Observe observe) {
    for (std::size_t i = 0; i < width; ++i) add(values[i]);
    observe();
    for (std::size_t i = width; i < values.size(); ++i) {
        remove(values[i - width]);
        add(values[i]);
        observe();
    }
}

}  // namespace window_stat_detail

inline std::vector<std::size_t> sliding_distinct_counts(const std::vector<std::int64_t>& values, std::size_t width) {
    assert(1 <= width && width <= values.size());
    const auto ranked = window_stat_detail::compress(values);
    std::vector<std::size_t> frequency(ranked.values.size()), result;
    result.reserve(values.size() - width + 1);
    std::size_t distinct = 0;
    window_stat_detail::slide(ranked.ranks, width,
        [&](auto p) { if (frequency[p]++ == 0) ++distinct; },
        [&](auto p) { if (--frequency[p] == 0) --distinct; },
        [&] { result.push_back(distinct); });
    return result;
}

// Modes break frequency ties by the smaller value.
inline std::vector<std::int64_t> sliding_modes(const std::vector<std::int64_t>& values, std::size_t width) {
    assert(1 <= width && width <= values.size());
    const auto ranked = window_stat_detail::compress(values);
    std::set<std::pair<std::int64_t, std::size_t>> ordered;
    std::vector<std::int64_t> frequency(ranked.values.size()), result;
    result.reserve(values.size() - width + 1);
    const auto update = [&](std::size_t p, std::int64_t delta) {
        if (frequency[p] > 0) ordered.erase({-frequency[p], p});
        frequency[p] += delta;
        if (frequency[p] > 0) ordered.emplace(-frequency[p], p);
    };
    window_stat_detail::slide(ranked.ranks, width,
        [&](auto p) { update(p, 1); },
        [&](auto p) { update(p, -1); },
        [&] { result.push_back(ranked.values[ordered.begin()->second]); });
    return result;
}

inline std::vector<std::size_t> sliding_mex(const std::vector<std::int64_t>& values, std::size_t width) {
    assert(1 <= width && width <= values.size());
    std::vector<std::size_t> frequency(width + 1), result;
    result.reserve(values.size() - width + 1);
    FenwickTree missing(std::vector<std::int64_t>(width + 1, 1));
    const auto in_domain = [width](std::int64_t value) { return value >= 0 && static_cast<std::uint64_t>(value) <= width; };
    window_stat_detail::slide(values, width,
        [&](auto p) { if (in_domain(p) && frequency[p]++ == 0) missing.add(p, -1); },
        [&](auto p) { if (in_domain(p) && --frequency[p] == 0) missing.add(p, 1); },
        [&] { result.push_back(*missing.find_by_order(0)); });
    return result;
}

struct SlidingMedianCost {
    std::int64_t median, cost;
};

// Use the lower median. Cost is the sum of absolute deviations from it.
inline std::vector<SlidingMedianCost> sliding_median_costs(const std::vector<std::int64_t>& values,
                                                         std::size_t width) {
    assert(1 <= width && width <= values.size());
    std::vector<SlidingMedianCost> result;
    result.reserve(values.size() - width + 1);
    if (width == 1) {
        for (const auto value : values) {
            result.push_back({value, 0});
        }
        return result;
    }
    const auto ranked = window_stat_detail::compress(values);
    FenwickTree counts(ranked.values.size()), sums(ranked.values.size());
    std::int64_t total = 0;
    const auto update = [&](std::size_t p, std::int64_t delta) {
        counts.add(p, delta);
        const auto change = ranked.values[p] * delta;
        sums.add(p, change);
        total += change;
    };
    window_stat_detail::slide(ranked.ranks, width,
        [&](auto p) { update(p, 1); },
        [&](auto p) { update(p, -1); },
        [&] {
            const auto p = *counts.find_by_order((width - 1) / 2);
            const auto median = ranked.values[p];
            const auto smaller = counts.prefix_sum(p), sum = sums.prefix_sum(p);
            const auto cost = (median * smaller - sum) +
                              (total - sum - median * (static_cast<std::int64_t>(width) - smaller));
            result.push_back({median, cost});
        });
    return result;
}

inline std::vector<std::int64_t> sliding_inversion_counts(const std::vector<std::int64_t>& values,
                                                          std::size_t width) {
    assert(1 <= width && width <= values.size());
    const auto ranked = window_stat_detail::compress(values);
    FenwickTree counts(ranked.values.size());
    std::int64_t size = 0, inversions = 0;
    std::vector<std::int64_t> result;
    result.reserve(values.size() - width + 1);
    window_stat_detail::slide(ranked.ranks, width,
        [&](auto p) {
            inversions += size - counts.prefix_sum(p + 1);
            ++size;
            counts.add(p, 1);
        },
        [&](auto p) {
            inversions -= counts.prefix_sum(p);
            --size;
            counts.add(p, -1);
        },
        [&] { result.push_back(inversions); });
    return result;
}

}  // namespace cp
#endif
