// SPDX-License-Identifier: MIT
#ifndef CP_SLIDING_HISTOGRAM_AREA_HPP
#define CP_SLIDING_HISTOGRAM_AREA_HPP

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <utility>
#include <vector>

#include "data-structures/li_chao_tree.hpp"

namespace cp {

// Maximum rectangle made of consecutive bars inside each width-k window.
inline std::vector<std::int64_t> sliding_histogram_areas(const std::vector<std::int64_t>& heights,
                                                        std::size_t k) {
    assert(1 <= k && k <= heights.size());
    const auto n = static_cast<std::int64_t>(heights.size());
    const auto width = static_cast<std::int64_t>(k);
    const auto windows = n - width + 1;
    std::vector<std::int64_t> coordinates(windows);
    std::iota(coordinates.begin(), coordinates.end(), std::int64_t{0});
    LiChaoTree envelope(std::move(coordinates));

    const auto add = [&](std::int64_t left, std::int64_t right, AffineLine line) {
        left = std::max<std::int64_t>(left, 0);
        right = std::min(right, windows);
        if (left < right) envelope.add_segment(left, right, {-line.slope, -line.intercept});
    };

    // Each span is as tall as its minimum bar. Its overlap with a moving
    // window rises, stays constant, then falls as the start position increases.
    const auto span = [&](std::int64_t left, std::int64_t right, std::int64_t height) {
        const auto plateau_begin = std::min(left, right - width);
        const auto plateau_end = std::max(left, right - width) + 1;
        const auto overlap = std::min(width, right - left);
        add(left - width + 1, plateau_begin, {height, height * (width - left)});
        add(plateau_begin, plateau_end, {0, height * overlap});
        add(plateau_end, right, {-height, height * right});
    };

    std::vector<std::pair<std::int64_t, std::int64_t>> stack;
    for (std::int64_t i = 0; i < n; ++i) {
        const auto height = heights[i];
        auto left = i;
        while (!stack.empty() && stack.back().second > height) {
            const auto [start, taller] = stack.back();
            span(start, i, taller);
            left = start;
            stack.pop_back();
        }
        if (stack.empty() || stack.back().second < height) stack.emplace_back(left, height);
    }
    for (const auto& [left, height] : stack) span(left, n, height);

    std::vector<std::int64_t> result;
    result.reserve(windows);
    for (std::int64_t start = 0; start < windows; ++start) result.push_back(-*envelope.minimum(start));
    return result;
}

}  // namespace cp
#endif
