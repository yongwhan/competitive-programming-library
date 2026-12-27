// SPDX-License-Identifier: MIT
#ifndef CP_FURTHEST_PAIR_HPP
#define CP_FURTHEST_PAIR_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <vector>

#include "geometry/convex_hull.hpp"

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

    Point first = hull.front();
    Point second = hull.back();
    std::int64_t best = 0;
    const auto consider = [&](Point a, Point b) {
        const auto dx = a.x - b.x;
        const auto dy = a.y - b.y;
        const auto distance = dx * dx + dy * dy;
        if (distance > best) {
            first = a;
            second = b;
            best = distance;
        }
    };

    if (hull.size() == 2) {
        consider(first, second);
    } else {
        std::size_t opposite = 1;
        for (std::size_t i = 0; i < hull.size(); ++i) {
            const auto next = (i + 1) % hull.size();
            const auto area = [&](std::size_t j) {
                return orientation(hull[i], hull[next], hull[j]);
            };
            auto following = (opposite + 1) % hull.size();
            while (area(following) > area(opposite)) {
                opposite = following;
                following = (opposite + 1) % hull.size();
            }
            consider(hull[i], hull[opposite]);
            consider(hull[next], hull[opposite]);
            if (area(following) == area(opposite)) {
                consider(hull[i], hull[following]);
                consider(hull[next], hull[following]);
            }
        }
    }

    const auto a = static_cast<std::size_t>(std::find(points.begin(), points.end(), first) - points.begin());
    const auto b = static_cast<std::size_t>(std::find(points.begin(), points.end(), second) - points.begin());
    return FurthestPair{std::min(a, b), std::max(a, b), best};
}

}  // namespace cp
#endif
