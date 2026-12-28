// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_FURTHEST_PAIR_HPP
#define CP_PRINT_FURTHEST_PAIR_HPP
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <vector>
#include "geometry/convex_hull.hpp"

namespace cp {
struct FurthestPair { std::size_t first, second; std::int64_t squared_distance; };

inline std::optional<FurthestPair> furthest_pair(const std::vector<Point>& points) {
    if (points.size() < 2) return {};
    auto hull = convex_hull(points);
    auto n = hull.size();
    if (n == 1) return FurthestPair{0,1,0};
    FurthestPair best{};
    auto check = [&](std::size_t i, std::size_t j) {
        auto dx = hull[i].x-hull[j].x, dy = hull[i].y-hull[j].y;
        auto d = dx*dx+dy*dy;
        if (best.squared_distance < d) best = {i,j,d};
    };
    for (std::size_t i = 0, j = 1; i < n; ++i) {
        auto k = (i+1)%n;
        auto area = [&](std::size_t p) { return orientation(hull[i],hull[k],hull[p]); };
        while (area((j+1)%n) > area(j)) j = (j+1)%n;
        check(i,j);
        check(k,j);
        auto next = (j+1)%n;
        if (area(next) == area(j)) { check(i,next); check(k,next); }
    }
    auto index = [&](std::size_t i) { return std::find(points.begin(),points.end(),hull[i])-points.begin(); };
    best.first = index(best.first);
    best.second = index(best.second);
    if (best.first > best.second) std::swap(best.first,best.second);
    return best;
}
} // namespace cp
#endif
