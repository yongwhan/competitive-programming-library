// SPDX-License-Identifier: MIT
#ifndef CP_PREFIX_AVERAGES_HPP
#define CP_PREFIX_AVERAGES_HPP

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <utility>
#include <vector>

namespace cp {

// For each right endpoint, return the longest maximum-average nonempty suffix.
// Differences of prefix sums multiplied by input length must fit int64_t.
inline std::vector<std::size_t> maximum_suffix_average_lengths(const std::vector<int>& values) {
    const auto n = values.size();
    std::vector<std::int64_t> prefix(n + 1);
    for (std::size_t i = 0; i < n; ++i) prefix[i + 1] = prefix[i] + values[i];
    const auto slope_less = [&](std::size_t a, std::size_t b, std::size_t c, std::size_t d) {
        return (prefix[b] - prefix[a]) * static_cast<std::int64_t>(d - c)
             < (prefix[d] - prefix[c]) * static_cast<std::int64_t>(b - a);
    };
    std::vector<std::size_t> hull{0}, result;
    result.reserve(n);
    for (std::size_t end = 1; end <= n; ++end) {
        std::size_t left = 0, right = hull.size() - 1;
        while (left < right) {
            const auto middle = (left + right) / 2;
            if (slope_less(hull[middle], end, hull[middle + 1], end)) left = middle + 1;
            else right = middle;
        }
        result.push_back(end - hull[left]);
        while (hull.size() >= 2 &&
               !slope_less(hull[hull.size() - 2], hull.back(), hull.back(), end)) {
            hull.pop_back();
        }
        hull.push_back(end);
    }
    return result;
}

// Approximate maximum combined average of two nonempty prefixes.
inline std::pair<std::size_t, std::size_t> maximum_average_prefix_pair(
        const std::vector<int>& first, const std::vector<int>& second) {
    assert(!first.empty() && !second.empty());
    const auto sums = [](const std::vector<int>& values) {
        std::vector<std::int64_t> result(values.size() + 1);
        for (std::size_t i = 0; i < values.size(); ++i) result[i + 1] = result[i] + values[i];
        return result;
    };
    const auto a = sums(first), b = sums(second);
    const auto best = [](const std::vector<std::int64_t>& prefix, long double target) {
        std::pair<std::size_t, long double> result{1, prefix[1] - target};
        for (std::size_t i = 2; i < prefix.size(); ++i) {
            const auto surplus = prefix[i] - target * i;
            if (surplus > result.second) result = {i, surplus};
        }
        return result;
    };
    const auto [min_a, max_a] = std::minmax_element(first.begin(), first.end());
    const auto [min_b, max_b] = std::minmax_element(second.begin(), second.end());
    long double low = std::min(*min_a, *min_b), high = std::max(*max_a, *max_b);
    std::pair<std::size_t, std::size_t> answer{1, 1};
    for (int iteration = 0; iteration < 64; ++iteration) {
        const auto target = (low + high) / 2;
        const auto [i, x] = best(a, target);
        const auto [j, y] = best(b, target);
        if (x + y >= 0) {
            low = target;
            answer = {i, j};
        } else high = target;
    }
    return answer;
}

}  // namespace cp
#endif
