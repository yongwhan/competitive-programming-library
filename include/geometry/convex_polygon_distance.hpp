// SPDX-License-Identifier: MIT
#ifndef CP_CONVEX_POLYGON_DISTANCE_HPP
#define CP_CONVEX_POLYGON_DISTANCE_HPP
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <limits>
#include <utility>
#include <vector>

#include "geometry/minkowski_sum.hpp"

namespace cp {
inline long double convex_polygon_distance(std::vector<Point> a, std::vector<Point> b) {
    using Wide = __int128_t;
    for (auto& p : b) p = {-p.x,-p.y};
    const auto diff = minkowski_sum(std::move(a),std::move(b));
    bool contains = diff.size() >= 3;
    long double best = std::numeric_limits<long double>::infinity();
    for (std::size_t i = 0; i < diff.size(); ++i) {
        const auto u = diff[i], v = diff[(i+1)%diff.size()];
        const Wide x = v.x-u.x, y = v.y-u.y;
        const Wide det = Wide(u.x)*v.y-Wide(u.y)*v.x;
        const Wide dot = -u.x*x-u.y*y, length = x*x+y*y;
        contains &= det >= 0;
        const auto d = dot <= 0 ? std::hypot(u.x*1.L,u.y*1.L)
            : dot >= length ? std::hypot(v.x*1.L,v.y*1.L)
            : std::abs(static_cast<long double>(det))/std::sqrt(static_cast<long double>(length));
        best = std::min(best,d);
    }
    return contains ? 0 : best;
}
} // namespace cp
#endif
