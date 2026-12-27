// SPDX-License-Identifier: MIT
#ifndef CP_RECTANGLE_UNION_HPP
#define CP_RECTANGLE_UNION_HPP

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace cp {

struct AxisAlignedRectangle {
    std::int64_t left, bottom, right, top;
};

struct RectangleUnion {
    std::int64_t area = 0;
    std::int64_t perimeter = 0;
};

// Ordered bounds, coordinates within [-10^9, 10^9]. Zero-area rectangles are ignored.
inline RectangleUnion rectangle_union(const std::vector<AxisAlignedRectangle>& rectangles) {
    struct Event {
        std::int64_t x, bottom, top;
        bool entering;
    };
    struct Coverage {
        std::int64_t length = 0;
        std::int64_t components = 0;
        std::size_t full_count = 0;
        bool includes_first = false;
        bool includes_last = false;
    };
    std::vector<Event> events;
    std::vector<std::int64_t> ys;
    events.reserve(2 * rectangles.size());
    ys.reserve(2 * rectangles.size());
    for (const auto& rect : rectangles) {
        assert(rect.left <= rect.right && rect.bottom <= rect.top);
        if (rect.left == rect.right || rect.bottom == rect.top) {
            continue;
        }
        events.push_back({rect.left, rect.bottom, rect.top, true});
        events.push_back({rect.right, rect.bottom, rect.top, false});
        ys.push_back(rect.bottom);
        ys.push_back(rect.top);
    }
    if (events.empty()) {
        return {};
    }
    std::sort(ys.begin(), ys.end());
    ys.erase(std::unique(ys.begin(), ys.end()), ys.end());
    std::sort(events.begin(), events.end(), [](const Event& a, const Event& b) {
        return a.x != b.x ? a.x < b.x : a.entering > b.entering;
    });

    // The leaves represent the gaps between consecutive compressed coordinates.
    std::vector<Coverage> tree(4 * (ys.size() - 1));
    const auto update = [&](const auto& self, std::size_t node, std::size_t begin,
                            std::size_t end, std::size_t low, std::size_t high,
                            bool entering) -> void {
        auto& current = tree[node];
        if (low <= begin && end <= high) {
            if (entering) {
                ++current.full_count;
            } else {
                assert(current.full_count > 0);
                --current.full_count;
            }
        } else {
            const auto mid = begin + (end - begin) / 2;
            if (low < mid) {
                self(self, 2 * node, begin, mid, low, high, entering);
            }
            if (mid < high) {
                self(self, 2 * node + 1, mid, end, low, high, entering);
            }
        }
        if (current.full_count != 0) {
            current.length = ys[end] - ys[begin];
            current.components = 1;
            current.includes_first = current.includes_last = true;
        } else if (end - begin == 1) {
            current = {};
        } else {
            const auto& left = tree[2 * node];
            const auto& right = tree[2 * node + 1];
            current.length = left.length + right.length;
            current.components = left.components + right.components
                                 - (left.includes_last && right.includes_first);
            current.includes_first = left.includes_first;
            current.includes_last = right.includes_last;
        }
    };

    RectangleUnion result;
    auto previous_x = events.front().x;
    for (const auto& event : events) {
        const auto width = event.x - previous_x;
        const auto before = tree[1].length;
        result.area += width * before;
        result.perimeter += 2 * width * tree[1].components;
        const auto low = static_cast<std::size_t>(
            std::lower_bound(ys.begin(), ys.end(), event.bottom) - ys.begin());
        const auto high = static_cast<std::size_t>(
            std::lower_bound(ys.begin(), ys.end(), event.top) - ys.begin());
        update(update, 1, 0, ys.size() - 1, low, high, event.entering);
        const auto after = tree[1].length;
        result.perimeter += event.entering ? after - before : before - after;
        previous_x = event.x;
    }
    return result;
}

}  // namespace cp
#endif
