// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_RECTANGLE_UNION_HPP
#define CP_PRINT_RECTANGLE_UNION_HPP
#include <algorithm>
#include <cstdint>
#include <vector>

namespace cp {
using std::sort;
struct AxisAlignedRectangle { std::int64_t left, bottom, right, top; };
struct RectangleUnion { std::int64_t area; };

inline RectangleUnion rectangle_union(const std::vector<AxisAlignedRectangle>& rectangles) {
    using Int = std::int64_t;
    struct Event { Int x, bottom, top; int delta; };
    std::vector<Event> events;
    std::vector<Int> ys;
    for (const auto& r : rectangles) if (r.left < r.right && r.bottom < r.top) {
        events.push_back({r.left, r.bottom, r.top, 1});
        events.push_back({r.right, r.bottom, r.top, -1});
        ys.insert(ys.end(), {r.bottom, r.top});
    }
    if (events.empty()) return {0};
    sort(ys.begin(), ys.end());
    ys.erase(std::unique(ys.begin(), ys.end()), ys.end());
    sort(events.begin(), events.end(), [](Event a, Event b) { return a.x < b.x; });
    std::vector<int> cover(4 * ys.size());
    std::vector<Int> length(cover.size());
    auto update = [&](auto&& self, int i, int l, int r, int a, int b, int delta) -> void {
        if (b <= l || r <= a) return;
        if (a <= l && r <= b) cover[i] += delta;
        else {
            int m = (l + r) / 2;
            self(self, 2*i, l, m, a, b, delta);
            self(self, 2*i+1, m, r, a, b, delta);
        }
        length[i] = cover[i] ? ys[r]-ys[l] : r-l == 1 ? 0 : length[2*i]+length[2*i+1];
    };
    Int area = 0, previous = events.front().x;
    for (auto event : events) {
        area += length[1] * (event.x - previous);
        previous = event.x;
        int lo = static_cast<int>(std::lower_bound(ys.begin(), ys.end(), event.bottom)-ys.begin());
        int hi = static_cast<int>(std::lower_bound(ys.begin(), ys.end(), event.top)-ys.begin());
        update(update, 1, 0, static_cast<int>(ys.size())-1, lo, hi, event.delta);
    }
    return {area};
}
} // namespace cp
#endif
