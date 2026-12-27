// SPDX-License-Identifier: MIT
#ifndef CP_CIRCUMCIRCLE_HPP
#define CP_CIRCUMCIRCLE_HPP
#include <cmath>
#include <optional>

#include "geometry/circle_intersection.hpp"

namespace cp {
inline std::optional<Circle> circumcircle(CirclePoint a, CirclePoint b, CirclePoint c) {
    const auto x = b.x-a.x, y = b.y-a.y, u = c.x-a.x, v = c.y-a.y;
    const auto det = 2*(x*v-y*u);
    if (!det) return std::nullopt;
    const auto m = x*x+y*y, n = u*u+v*v;
    const auto cx = (m*v-n*y)/det, cy = (x*n-u*m)/det;
    return Circle{{a.x+cx,a.y+cy},std::hypot(cx,cy)};
}
} // namespace cp
#endif
