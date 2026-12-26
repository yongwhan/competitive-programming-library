// SPDX-License-Identifier: MIT

#ifndef CP_CONVEX_HULL_HPP
#define CP_CONVEX_HULL_HPP

#include <algorithm>
#include <cstdint>
#include <vector>

namespace cp {

struct Point {
    std::int64_t x;
    std::int64_t y;

    friend bool operator==(Point a, Point b) {
        return a.x == b.x && a.y == b.y;
    }

    friend bool operator<(Point a, Point b) {
        return a.x < b.x || (a.x == b.x && a.y < b.y);
    }
};

// Point coordinates must lie in [-1'000'000'000, 1'000'000'000].
inline std::int64_t orientation(Point a, Point b, Point c) {
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}

// Counterclockwise vertices, starting at the lexicographically smallest point.
// A collinear set returns its endpoints. The first vertex is never repeated.
inline std::vector<Point> convex_hull(std::vector<Point> points) {
    std::sort(points.begin(), points.end());
    points.erase(std::unique(points.begin(), points.end()), points.end());
    if (points.size() < 2) {
        return points;
    }

    const auto build_chain = [](auto first, auto last) {
        std::vector<Point> chain;
        for (; first != last; ++first) {
            while (chain.size() >= 2 &&
                   orientation(chain[chain.size() - 2], chain.back(), *first) <= 0) {
                chain.pop_back();
            }
            chain.push_back(*first);
        }
        return chain;
    };

    auto lower = build_chain(points.begin(), points.end());
    auto upper = build_chain(points.rbegin(), points.rend());
    lower.pop_back();
    upper.pop_back();
    lower.insert(lower.end(), upper.begin(), upper.end());
    return lower;
}

}  // namespace cp

#endif
