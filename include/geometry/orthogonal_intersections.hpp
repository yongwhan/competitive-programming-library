// SPDX-License-Identifier: MIT
#ifndef CP_ORTHOGONAL_INTERSECTIONS_HPP
#define CP_ORTHOGONAL_INTERSECTIONS_HPP

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <vector>

#include "data-structures/fenwick_tree.hpp"

namespace cp {

struct HorizontalSegment {
    std::int64_t left, right, y;
};

struct VerticalSegment {
    std::int64_t x, bottom, top;
};

// Counts intersecting horizontal-vertical pairs of closed segments, with multiplicity.
inline std::int64_t count_orthogonal_intersections(
    const std::vector<HorizontalSegment>& horizontal, const std::vector<VerticalSegment>& vertical) {
    enum class Kind { enter, query, leave };
    struct Event {
        std::int64_t x, bottom, top;
        Kind kind;
    };
    std::vector<Event> events;
    std::vector<std::int64_t> ys;
    events.reserve(horizontal.size() * 2 + vertical.size());
    ys.reserve(horizontal.size());
    for (const auto& segment : horizontal) {
        assert(segment.left <= segment.right);
        events.push_back({segment.left, segment.y, segment.y, Kind::enter});
        events.push_back({segment.right, segment.y, segment.y, Kind::leave});
        ys.push_back(segment.y);
    }
    for (const auto& segment : vertical) {
        assert(segment.bottom <= segment.top);
        events.push_back({segment.x, segment.bottom, segment.top, Kind::query});
    }
    std::sort(ys.begin(), ys.end());
    ys.erase(std::unique(ys.begin(), ys.end()), ys.end());
    std::sort(events.begin(), events.end(), [](const Event& a, const Event& b) {
        return a.x != b.x ? a.x < b.x : a.kind < b.kind;
    });

    FenwickTree active(ys.size());
    std::int64_t result = 0;
    for (const auto& event : events) {
        const auto bottom = static_cast<std::size_t>(
            std::lower_bound(ys.begin(), ys.end(), event.bottom) - ys.begin());
        if (event.kind == Kind::query) {
            const auto top = static_cast<std::size_t>(
                std::upper_bound(ys.begin(), ys.end(), event.top) - ys.begin());
            result += active.range_sum(bottom, top);
        } else {
            active.add(bottom, event.kind == Kind::enter ? 1 : -1);
        }
    }
    return result;
}

}  // namespace cp
#endif
