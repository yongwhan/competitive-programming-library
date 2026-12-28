// SPDX-License-Identifier: MIT

#ifndef CP_CONVEX_HULL_HPP
#define CP_CONVEX_HULL_HPP

#include <algorithm>
#include <vector>
#include "geometry/integer_point.hpp"

namespace cp {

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
