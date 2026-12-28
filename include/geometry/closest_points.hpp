// SPDX-License-Identifier: MIT
#ifndef CP_CLOSEST_POINTS_HPP
#define CP_CLOSEST_POINTS_HPP
#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <set>
#include <utility>
#include <vector>
#include "geometry/integer_point.hpp"

namespace cp {
using std::int64_t;
using std::min;
using std::pair;
using std::set;
using std::size_t;
using std::sort;
using std::sqrt;
using std::vector;

// Sweep adapted from Simon Lindholm's CC0 KACTL ClosestPair.h.
// https://github.com/kth-competitive-programming/kactl/blob/9e037d40fb003cc5cf3d2db6c54c13bca2ff83e4/content/geometry/ClosestPair.h
// Requires at least two points under the integer Point coordinate bounds.
inline pair<Point,Point> closest_points(vector<Point> points) {
    assert(points.size() >= 2);
    sort(points.begin(),points.end(),[](Point a, Point b) { return a.y < b.y; });
    pair<int64_t,pair<Point,Point>> best{INT64_MAX,{}};
    set<Point> strip;
    size_t first = 0;
    for (auto p : points) {
        if (!best.first) break;
        auto r = 1+int64_t(sqrt(static_cast<long double>(best.first)));
        while (p.y-points[first].y >= r) strip.erase(points[first++]);
        auto lo = strip.lower_bound({p.x-r,p.y}), hi = strip.upper_bound({p.x+r,p.y});
        for (; lo != hi; ++lo) best = min(best,{squared_distance(*lo,p),{*lo,p}});
        strip.insert(p);
    }
    return best.second;
}
} // namespace cp
#endif
