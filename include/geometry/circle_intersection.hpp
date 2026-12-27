// SPDX-License-Identifier: MIT
#ifndef CP_CIRCLE_INTERSECTION_HPP
#define CP_CIRCLE_INTERSECTION_HPP
#include <algorithm>
#include <array>
#include <cmath>

namespace cp {
struct CirclePoint { long double x, y; };
struct Circle { CirclePoint center; long double radius; };

struct CircleIntersection {
    int count; // -1 coincident, 0 disjoint, 1 tangent, 2 crossing
    std::array<CirclePoint, 2> points;
};

// Nonnegative radii. eps is relative to max(distance, radius1, radius2).
inline CircleIntersection intersect_circles(Circle a, Circle b, long double eps = 1e-12L) {
    const auto dx = b.center.x-a.center.x, dy = b.center.y-a.center.y;
    const auto distance = std::hypot(dx,dy);
    const auto scale = std::max({distance, a.radius, b.radius});
    if (!distance) {
        if (std::abs(a.radius-b.radius) > eps*scale) return {0,{}};
        if (scale) return {-1,{}};
        return {1,{a.center,a.center}};
    }
    const auto d = distance/scale, r = a.radius/scale, s = b.radius/scale;
    const auto sum = r+s, diff = std::abs(r-s);
    if (d > sum+eps || d < diff-eps) return {0,{}};

    const auto x = dx/distance, y = dy/distance;
    const auto t = scale*(d + (r-s)*sum/d)/2;
    const CirclePoint base{a.center.x+t*x, a.center.y+t*y};
    if (std::abs(sum-d) <= eps || std::abs(d-diff) <= eps)
        return {1,{base,base}};
    const auto height = scale*std::sqrt((sum-d)*(sum+d)*(d-diff)*(d+diff))/(2*d);
    return {2,{{{base.x-y*height,base.y+x*height},
                {base.x+y*height,base.y-x*height}}}};
}
} // namespace cp
#endif
