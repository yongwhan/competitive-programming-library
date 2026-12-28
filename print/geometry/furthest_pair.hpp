// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_FURTHEST_PAIR_HPP
#define CP_PRINT_FURTHEST_PAIR_HPP
#include "../notation.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <vector>
#include "geometry/convex_hull.hpp"
#include "geometry/hull_diameter.hpp"

namespace cp {
using std::int64_t;
using std::minmax;
using std::optional;
using std::size_t;
using std::vector;

struct FurthestPair { size_t first, second; int64_t squared_distance; };

inline optional<FurthestPair> furthest_pair(const vector<Point>& points) {
    if (points.size() < 2) return {};
    auto hull = convex_hull(points);
    if (hull.size() == 1) return FurthestPair{0,1,0};
    auto [first,second] = hull_diameter(hull);
    auto index = [&](size_t i) { return std::find(CP_ALL(points),hull[i])-points.begin(); };
    auto [a,b] = minmax({size_t(index(first)),size_t(index(second))});
    return FurthestPair{a,b,squared_distance(hull[first],hull[second])};
}
} // namespace cp
#endif
