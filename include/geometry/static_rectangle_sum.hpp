// SPDX-License-Identifier: MIT
#ifndef CP_STATIC_RECTANGLE_SUM_HPP
#define CP_STATIC_RECTANGLE_SUM_HPP

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <vector>

#include "data-structures/fenwick_tree.hpp"

namespace cp {

struct WeightedPoint {
    std::int64_t x, y, weight;
};

struct RectangleSumQuery {
    std::int64_t left, bottom, right, top;
};

// Sum static point weights in half-open rectangles, in original query order.
inline std::vector<std::int64_t> static_rectangle_sums(
    std::vector<WeightedPoint> points, const std::vector<RectangleSumQuery>& queries) {
    struct Event {
        std::int64_t x;
        std::size_t low, high, query;
        bool left;
    };
    std::vector<std::int64_t> ys;
    ys.reserve(points.size());
    for (const auto& point : points) {
        ys.push_back(point.y);
    }
    std::sort(ys.begin(), ys.end());
    ys.erase(std::unique(ys.begin(), ys.end()), ys.end());
    std::sort(points.begin(), points.end(), [](const auto& a, const auto& b) { return a.x < b.x; });
    const auto rank = [&](std::int64_t y) {
        return static_cast<std::size_t>(std::lower_bound(ys.begin(), ys.end(), y) - ys.begin());
    };

    std::vector<Event> events;
    events.reserve(2 * queries.size());
    for (std::size_t i = 0; i < queries.size(); ++i) {
        const auto& rect = queries[i];
        assert(rect.left <= rect.right && rect.bottom <= rect.top);
        if (rect.left == rect.right || rect.bottom == rect.top) {
            continue;
        }
        const auto low = rank(rect.bottom);
        const auto high = rank(rect.top);
        events.push_back({rect.left, low, high, i, true});
        events.push_back({rect.right, low, high, i, false});
    }
    std::sort(events.begin(), events.end(), [](const Event& a, const Event& b) { return a.x < b.x; });

    FenwickTree added(ys.size());
    std::vector<std::int64_t> starts(queries.size()), answers(queries.size());
    std::size_t next = 0;
    for (const auto& event : events) {
        while (next < points.size() && points[next].x < event.x) {
            added.add(rank(points[next].y), points[next].weight);
            ++next;
        }
        const auto sum = added.range_sum(event.low, event.high);
        if (event.left) {
            starts[event.query] = sum;
        } else {
            answers[event.query] = sum - starts[event.query];
        }
    }
    return answers;
}

}  // namespace cp
#endif
