// SPDX-License-Identifier: MIT
#ifndef CP_CIRCLE_POLYGON_AREA_HPP
#define CP_CIRCLE_POLYGON_AREA_HPP
#include <array>
#include <cmath>
#include <cstddef>
#include <vector>

#include "geometry/circle_intersection.hpp"

namespace cp {
// Unsigned common area of a disk and a simple polygon, either winding.
inline long double circle_polygon_intersection_area(
    Circle c, const std::vector<CirclePoint>& p) {
    if (!c.radius || p.size() < 3) return 0;
    auto relative = [&](CirclePoint q) -> CirclePoint {
        return {(q.x-c.center.x)/c.radius, (q.y-c.center.y)/c.radius};
    };
    auto cross = [](CirclePoint a, CirclePoint b) { return a.x*b.y-a.y*b.x; };
    auto dot = [](CirclePoint a, CirclePoint b) { return a.x*b.x+a.y*b.y; };
    long double twice = 0;
    auto a = relative(p.back());
    for (auto point : p) {
        const auto b = relative(point);
        const CirclePoint dir{b.x-a.x,b.y-a.y};
        const auto length = std::hypot(dir.x,dir.y);
        if (!length) continue;
        const CirclePoint u{dir.x/length,dir.y/length};
        std::array<long double, 4> cuts{};
        int end = 1;
        const auto height = std::abs(cross(a,u));
        if (height < 1) {
            const auto mid = -dot(a,u);
            const auto offset = std::sqrt((1-height)*(1+height));
            for (auto t : {mid-offset,mid+offset})
                if (0 < t && t < length) cuts[end++] = t;
        }
        cuts[end] = length;
        auto at = [&](long double t) -> CirclePoint { return {a.x+t*u.x,a.y+t*u.y}; };
        auto v = a;
        for (int i = 1; i <= end; ++i) {
            const auto w = i == end ? b : at(cuts[i]);
            const auto m = at(cuts[i-1] + (cuts[i]-cuts[i-1])/2);
            const auto area = cross(v,w);
            twice += dot(m,m) < 1 ? area : std::atan2(area,dot(v,w));
            v = w;
        }
        a = b;
    }
    return std::abs(twice)*c.radius/2*c.radius;
}
} // namespace cp
#endif
