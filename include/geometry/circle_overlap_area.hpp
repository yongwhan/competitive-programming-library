// SPDX-License-Identifier: MIT
#ifndef CP_CIRCLE_OVERLAP_AREA_HPP
#define CP_CIRCLE_OVERLAP_AREA_HPP
#include <algorithm>
#include <cmath>

#include "geometry/circle_intersection.hpp"

namespace cp {
inline long double circle_overlap_area(Circle a, Circle b) {
    const auto [r,R] = std::minmax(a.radius,b.radius);
    const auto d = std::hypot(a.center.x-b.center.x,a.center.y-b.center.y);
    const auto outer = r-(d-R);
    if (!r || outer <= 0) return 0;
    const auto diff = R-r;
    const auto inner = d < R/2 ? d-diff : (d-R)+r;
    if (inner <= 0) return std::acos(-1.L)*r*r;

    const auto k = diff/d;
    const auto x = inner*(1+k)/2-r*k;
    const auto h = std::sqrt(outer)
        *std::sqrt(d+R+r)*std::sqrt((inner/d)*(1+k))/2;
    auto segment = [h](long double radius, long double offset) {
        const auto t = std::atan2(h,offset), t2 = t*t;
        const auto area = t < 0.01L
            ? (2.L/3)*t*t2*(1-t2/5+2*t2*t2/105)
            : t-std::sin(2*t)/2;
        return radius*radius*area;
    };
    return segment(r,x)+segment(R,d-x);
}
} // namespace cp
#endif
