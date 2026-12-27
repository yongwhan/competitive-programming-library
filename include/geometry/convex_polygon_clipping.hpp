// SPDX-License-Identifier: MIT
#ifndef CP_CONVEX_POLYGON_CLIPPING_HPP
#define CP_CONVEX_POLYGON_CLIPPING_HPP
#include <cstddef>
#include <vector>

#include "geometry/circle_intersection.hpp"

namespace cp {
inline std::vector<CirclePoint> clip_convex_polygon(
    const std::vector<CirclePoint>& p, CirclePoint a, CirclePoint b) {
    if (p.empty()) return {};
    const auto dx = b.x-a.x, dy = b.y-a.y;
    auto side = [&](CirclePoint q) { return dx*(q.y-a.y)-dy*(q.x-a.x); };
    std::vector<CirclePoint> out;
    auto u = p.size() == 2 ? p.front() : p.back();
    auto s = side(u);
    for (auto v : p) {
        const auto t = side(v);
        if ((s < 0 && t > 0) || (s > 0 && t < 0)) {
            const auto f = s/(s-t);
            out.push_back({u.x+f*(v.x-u.x),u.y+f*(v.y-u.y)});
        }
        if (t >= 0) out.push_back(v);
        u = v;
        s = t;
    }
    return out;
}

inline std::vector<CirclePoint> intersect_convex_polygons(
    std::vector<CirclePoint> p, const std::vector<CirclePoint>& window) {
    if (window.size() < 3) return {};
    for (std::size_t i = 0, j = window.size()-1; i < window.size() && !p.empty(); j = i++)
        p = clip_convex_polygon(p,window[j],window[i]);
    return p;
}
} // namespace cp
#endif
