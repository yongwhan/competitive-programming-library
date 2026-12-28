// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_SEGMENT_INTERSECTION_HPP
#define CP_PRINT_SEGMENT_INTERSECTION_HPP
#include <algorithm>
#include "geometry/integer_point.hpp"

namespace cp {
using std::swap;
inline bool point_on_segment(Point p, Point a, Point b) {
    if (b < a) swap(a,b);
    return !(p < a || b < p) && !orientation(a,b,p);
}

inline bool segments_intersect(Point a, Point b, Point c, Point d) {
    if (b < a) swap(a,b);
    if (d < c) swap(c,d);
    auto side = [](Point u, Point v, Point p) {
        auto x = orientation(u,v,p);
        return (x > 0) - (x < 0);
    };
    return !(b < c || d < a)
        && side(a,b,c)*side(a,b,d) <= 0 && side(c,d,a)*side(c,d,b) <= 0;
}
} // namespace cp
#endif
