// SPDX-License-Identifier: MIT
#ifndef CP_LINE_HULL_INTERSECTION_HPP
#define CP_LINE_HULL_INTERSECTION_HPP
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <utility>
#include <vector>

#include "geometry/convex_hull.hpp"

namespace cp {
enum class LineHullKind { disjoint, tangent, overlap, crossing };

struct LineHullHit {
    LineHullKind kind;
    std::size_t first, second;
    bool whole_left;
};

class LineHull {
    std::vector<Point> h;

    Point edge(std::size_t i) const {
        const auto p = h[i], q = h[(i+1)%h.size()];
        return {q.x-p.x, q.y-p.y};
    }
    static bool angle_less(Point a, Point b) {
        auto lower = [](Point p) { return p.y < 0 || (p.y == 0 && p.x < 0); };
        if (lower(a) != lower(b)) return lower(a) < lower(b);
        return a.x*b.y > a.y*b.x;
    }
    std::size_t support(Point direction) const {
        std::size_t l = 0, r = h.size();
        while (l < r) {
            const auto m = l + (r-l)/2;
            if (angle_less(edge(m), direction)) l = m+1;
            else r = m;
        }
        return l % h.size();
    }

public:
    // Strictly convex CCW corners, at least three, no repeated vertex.
    explicit LineHull(std::vector<Point> hull) : h(std::move(hull)) {
        assert(h.size() >= 3);
        std::size_t first = 0;
        for (std::size_t i = 1; i < h.size(); ++i)
            if (angle_less(edge(i), edge(first))) first = i;
        std::rotate(h.begin(), h.begin()+first, h.end());
    }

    const std::vector<Point>& vertices() const { return h; }

    // A crossing returns the entering and leaving edge starts in CCW order.
    LineHullHit intersect(Point a, Point b) const {
        using Kind = LineHullKind;
        assert(!(a == b));
        const auto n = h.size();
        const Point d{b.x-a.x, b.y-a.y};
        auto side = [&](std::size_t i) { return orientation(a,b,h[i%n]); };
        const auto low = support(d), high = support({-d.x,-d.y});
        const auto lo = side(low), hi = side(high);
        if (lo > 0 || hi < 0) return {Kind::disjoint, 0, 0, lo > 0};
        if (!lo || !hi) {
            const auto i = !lo ? low : high, j = (i+1)%n;
            if (!side(j)) return {Kind::overlap, i, j, !lo};
            return {Kind::tangent, i, i, !lo};
        }
        auto crossing = [&](std::size_t l, std::size_t r, bool ascending) {
            if (r < l) r += n;
            while (r-l > 1) {
                const auto m = l + (r-l)/2;
                if (ascending ? side(m) < 0 : side(m) > 0) l = m;
                else r = m;
            }
            return l%n;
        };
        return {Kind::crossing, crossing(low,high,true), crossing(high,low,false), false};
    }
};
} // namespace cp
#endif
