// SPDX-License-Identifier: MIT
#ifndef CP_LINE_CIRCLE_INTERSECTION_HPP
#define CP_LINE_CIRCLE_INTERSECTION_HPP
#include <cmath>

#include "geometry/circle_intersection.hpp"

namespace cp {
inline CircleIntersection intersect_line_circle(Circle c, CirclePoint a,
                                               CirclePoint b, long double eps = 1e-12L) {
    const auto dx = b.x-a.x, dy = b.y-a.y;
    const auto len = std::hypot(dx,dy);
    if (!len) return {0,{}};
    const auto x = dx/len, y = dy/len;
    const auto d = (dx*(c.center.y-a.y)-dy*(c.center.x-a.x))/len;
    const auto gap = c.radius-std::abs(d), tol = eps*c.radius;
    if (gap < -tol) return {0,{}};
    const CirclePoint p{c.center.x+y*d,c.center.y-x*d};
    if (gap <= tol) return {1,{p,p}};
    const auto h = std::sqrt(gap)*std::sqrt(c.radius+std::abs(d));
    return {2,{{{p.x-h*x,p.y-h*y},{p.x+h*x,p.y+h*y}}}};
}
} // namespace cp
#endif
