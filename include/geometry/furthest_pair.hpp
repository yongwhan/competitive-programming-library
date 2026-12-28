// SPDX-License-Identifier: MIT
#ifndef CP_FURTHEST_PAIR_HPP
#define CP_FURTHEST_PAIR_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <vector>

#include "geometry/convex_hull.hpp"
#include "geometry/hull_diameter.hpp"

namespace cp {

struct FurthestPair {
    std::size_t first;
    std::size_t second;
    std::int64_t squared_distance;
};

// Returns distinct input indices, or nullopt for fewer than two points.
inline std::optional<FurthestPair> furthest_pair(const std::vector<Point>& points) {
    if (points.size() < 2) {
        return std::nullopt;
    }
    const auto hull = convex_hull(points);
    if (hull.size() == 1) {
        return FurthestPair{0, 1, 0};
    }

    auto [first,second] = hull_diameter(hull);
    auto index = [&](std::size_t i) {
        return static_cast<std::size_t>(std::find(points.begin(),points.end(),hull[i])-points.begin());
    };
    auto [a,b] = std::minmax({index(first),index(second)});
    return FurthestPair{a,b,squared_distance(hull[first],hull[second])};
}

}  // namespace cp
#endif
