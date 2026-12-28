// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_CONVEX_HULL_HPP
#define CP_PRINT_CONVEX_HULL_HPP
#include <algorithm>
#include <vector>
#include "geometry/integer_point.hpp"

namespace cp {
using std::int64_t;
using std::vector;

inline vector<Point> convex_hull(vector<Point> points) {
    std::sort(points.begin(),points.end());
    points.erase(std::unique(points.begin(),points.end()),points.end());
    if (points.size() < 2) return points;
    vector<Point> hull;
    for (int pass = 0; pass < 2; ++pass) {
        auto base = hull.size();
        for (auto p : points) {
            while (hull.size() >= base+2 && orientation(hull[hull.size()-2],hull.back(),p) <= 0)
                hull.pop_back();
            hull.push_back(p);
        }
        hull.pop_back();
        std::reverse(points.begin(),points.end());
    }
    return hull;
}
} // namespace cp
#endif
