// SPDX-License-Identifier: MIT
#ifndef CP_CIRCLE_TANGENTS_HPP
#define CP_CIRCLE_TANGENTS_HPP
#include <algorithm>
#include <cmath>
#include <vector>

#include "geometry/circle_intersection.hpp"

namespace cp {
struct CircleTangent {
    CirclePoint first, second, normal;
    bool inner;
};
struct CircleTangents {
    bool coincident = false;
    std::vector<CircleTangent> lines;
};

// First radius positive. A zero second radius gives tangents through a point.
inline CircleTangents circle_tangents(Circle a, Circle b, long double eps = 1e-12L) {
    const auto dx = b.center.x-a.center.x, dy = b.center.y-a.center.y;
    const auto d = std::hypot(dx,dy);
    if (!d) return {a.radius == b.radius, {}};
    const auto x = dx/d, y = dy/d;
    CircleTangents result;
    for (int sign : {1, -1}) {
        if (sign < 0 && !b.radius) break; // Identical families for a point.
        auto c = (a.radius - sign*b.radius)/d;
        if (std::abs(c) > 1+eps) continue;
        c = std::clamp(c, -1.L, 1.L);
        const bool one = 1-std::abs(c) <= eps;
        if (one) c = std::copysign(1.L, c);
        const auto s = std::sqrt((1-c)*(1+c));
        for (int flip : {1, -1}) {
            const auto u = x*c-flip*y*s, v = y*c+flip*x*s;
            result.lines.push_back({
                {a.center.x+a.radius*u, a.center.y+a.radius*v},
                {b.center.x+sign*b.radius*u, b.center.y+sign*b.radius*v},
                {u,v}, sign < 0
            });
            if (one) break;
        }
    }
    return result;
}
} // namespace cp
#endif
