// SPDX-License-Identifier: MIT

#ifndef CP_CONVEX_HULL_HPP
#define CP_CONVEX_HULL_HPP

#include <algorithm>
#include <utility>
#include <vector>
#include "geometry/integer_point.hpp"

namespace cp {

namespace detail {

inline std::vector<Point> build_convex_hull(std::vector<Point> points, bool keep_collinear) {
    std::sort(points.begin(), points.end());
    points.erase(std::unique(points.begin(), points.end()), points.end());
    if (points.size() < 2) {
        return points;
    }

    if (keep_collinear && std::all_of(points.begin() + 1, points.end() - 1, [&](Point p) {
            return orientation(points.front(), points.back(), p) == 0;
        })) {
        return points;
    }

    const auto build_chain = [keep_collinear](auto first, auto last) {
        std::vector<Point> chain;
        for (; first != last; ++first) {
            while (chain.size() >= 2) {
                const auto turn = orientation(chain[chain.size() - 2], chain.back(), *first);
                if (turn > 0 || (turn == 0 && keep_collinear)) break;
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

}  // namespace detail

// Counterclockwise corners, starting at the lexicographically smallest point.
// A collinear set returns its endpoints. The first point is never repeated.
inline std::vector<Point> convex_hull(std::vector<Point> points) {
    return detail::build_convex_hull(std::move(points), false);
}

// Counterclockwise boundary points, including points on the edges.
inline std::vector<Point> convex_hull_boundary(std::vector<Point> points) {
    return detail::build_convex_hull(std::move(points), true);
}

}  // namespace cp

#endif
