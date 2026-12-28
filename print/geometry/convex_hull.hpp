// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_CONVEX_HULL_HPP
#define CP_PRINT_CONVEX_HULL_HPP
#include "../notation.hpp"
#include <algorithm>
#include <vector>
#include "geometry/integer_point.hpp"

namespace cp {
using std::reverse;
using std::sort;
using std::int64_t;
using std::vector;

inline vector<Point> convex_hull(vector<Point> points) {
    sort(ALL(points));
    points.erase(std::unique(ALL(points)),points.end());
    if (points.size() < 2) return points;
    vector<Point> hull;
    REP(pass,2) {
        auto base = hull.size();
        for (auto p : points) {
            while (hull.size() >= base+2 && orientation(hull[hull.size()-2],hull.back(),p) <= 0)
                hull.pop_back();
            hull.push_back(p);
        }
        hull.pop_back();
        reverse(ALL(points));
    }
    return hull;
}
} // namespace cp
#endif
