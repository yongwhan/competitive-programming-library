// SPDX-License-Identifier: MIT
#ifndef CP_SEGMENT_INTERSECTION_HPP
#define CP_SEGMENT_INTERSECTION_HPP

#include <algorithm>
#include <cstdint>

#include "geometry/convex_hull.hpp"

namespace cp {

inline bool point_on_segment(Point p, Point a, Point b) {
    return std::min(a.x, b.x) <= p.x && p.x <= std::max(a.x, b.x)
        && std::min(a.y, b.y) <= p.y && p.y <= std::max(a.y, b.y)
        && orientation(a, b, p) == 0;
}

// Closed segments. Touching endpoints, collinear overlap and point segments count.
inline bool segments_intersect(Point a, Point b, Point c, Point d) {
    const auto ab_c = orientation(a, b, c);
    const auto ab_d = orientation(a, b, d);
    const auto cd_a = orientation(c, d, a);
    const auto cd_b = orientation(c, d, b);
    const auto opposite = [](std::int64_t u, std::int64_t v) {
        return (u < 0 && v > 0) || (u > 0 && v < 0);
    };
    return (opposite(ab_c, ab_d) && opposite(cd_a, cd_b))
        || (ab_c == 0 && point_on_segment(c, a, b))
        || (ab_d == 0 && point_on_segment(d, a, b))
        || (cd_a == 0 && point_on_segment(a, c, d))
        || (cd_b == 0 && point_on_segment(b, c, d));
}

}  // namespace cp
#endif
