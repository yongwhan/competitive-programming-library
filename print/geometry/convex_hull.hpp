// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_CONVEX_HULL_HPP
#define CP_PRINT_CONVEX_HULL_HPP
#include <algorithm>
#include <cstdint>
#include <vector>

namespace cp {
using std::int64_t;
using std::vector;

struct Point {
    int64_t x,y;
    friend bool operator==(Point a, Point b) { return a.x == b.x && a.y == b.y; }
    friend bool operator<(Point a, Point b) { return a.x == b.x ? a.y < b.y : a.x < b.x; }
};

inline auto orientation(Point a, Point b, Point c) {
    return (b.x-a.x)*(c.y-a.y)-(b.y-a.y)*(c.x-a.x);
}

inline auto squared_distance(Point a, Point b) {
    auto x = a.x-b.x, y = a.y-b.y;
    return x*x+y*y;
}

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
