// SPDX-License-Identifier: MIT
#ifndef CP_INTEGER_POINT_HPP
#define CP_INTEGER_POINT_HPP
#include <cstdint>

namespace cp {
struct Point {
    std::int64_t x,y;
    friend bool operator==(Point a, Point b) { return a.x == b.x && a.y == b.y; }
    friend bool operator<(Point a, Point b) { return a.x == b.x ? a.y < b.y : a.x < b.x; }
};

// Coordinates lie in [-1e9,1e9].
inline std::int64_t orientation(Point a, Point b, Point c) {
    return (b.x-a.x)*(c.y-a.y)-(b.y-a.y)*(c.x-a.x);
}

inline std::int64_t squared_distance(Point a, Point b) {
    auto x = a.x-b.x, y = a.y-b.y;
    return x*x+y*y;
}
} // namespace cp
#endif
