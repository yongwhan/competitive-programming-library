// SPDX-License-Identifier: MIT
#ifndef CP_POLYGON_CENTROID_HPP
#define CP_POLYGON_CENTROID_HPP
#include <cstddef>
#include <optional>
#include <vector>

#include "geometry/circle_intersection.hpp"

namespace cp {
inline std::optional<CirclePoint> polygon_centroid(const std::vector<CirclePoint>& p) {
    if (p.size() < 3) return std::nullopt;
    const auto o = p.front();
    long double area = 0, mx = 0, my = 0;
    for (std::size_t i = 2; i < p.size(); ++i) {
        const auto ax = p[i-1].x-o.x, ay = p[i-1].y-o.y;
        const auto bx = p[i].x-o.x, by = p[i].y-o.y;
        const auto w = ax*by-ay*bx;
        area += w;
        mx += w*(ax+bx);
        my += w*(ay+by);
    }
    if (!area) return std::nullopt;
    return CirclePoint{o.x+mx/(3*area),o.y+my/(3*area)};
}
} // namespace cp
#endif
