// SPDX-License-Identifier: MIT
#ifndef CP_TRIANGLE_INCIRCLE_HPP
#define CP_TRIANGLE_INCIRCLE_HPP
#include <cmath>
#include <optional>

#include "geometry/circle_intersection.hpp"

namespace cp {
inline std::optional<Circle> triangle_incircle(
    CirclePoint a, CirclePoint b, CirclePoint c) {
    const auto x = b.x-a.x, y = b.y-a.y;
    const auto u = c.x-a.x, v = c.y-a.y;
    const auto twice_area = std::abs(x*v-y*u);
    if (!twice_area) return std::nullopt;
    const auto ab = std::hypot(x,y), ac = std::hypot(u,v);
    const auto perimeter = ab+ac+std::hypot(c.x-b.x,c.y-b.y);
    const auto wb = ac/perimeter, wc = ab/perimeter;
    return Circle{{a.x+(x*wb+u*wc),a.y+(y*wb+v*wc)},twice_area/perimeter};
}
} // namespace cp
#endif
