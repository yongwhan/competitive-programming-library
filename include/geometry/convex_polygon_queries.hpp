// SPDX-License-Identifier: MIT
#ifndef CP_CONVEX_POLYGON_QUERIES_HPP
#define CP_CONVEX_POLYGON_QUERIES_HPP
#include <cstddef>
#include <vector>

#include "geometry/polygon.hpp"

namespace cp {
// Consecutive corners of a strictly convex polygon, either winding.
inline PointLocation point_in_convex_polygon(const std::vector<Point>& h, Point p) {
    using Location = PointLocation;
    const auto n = h.size();
    if (!n) return Location::outside;
    if (n <= 2)
        return point_on_segment(p, h.front(), h.back()) ? Location::boundary : Location::outside;
    const Point a = h[0];
    const bool ccw = orientation(a, h[1], h.back()) > 0;
    auto at = [&](std::size_t i) { return h[ccw ? i : n-i]; };
    const auto left = orientation(a, at(1), p);
    const auto right = orientation(a, at(n-1), p);
    if (left < 0 || right > 0) return Location::outside;
    if (!left || !right)
        return point_on_segment(p, a, at(!left ? 1 : n-1)) ? Location::boundary : Location::outside;
    std::size_t l = 1, r = n-1;
    while (r-l > 1) {
        const auto m = l + (r-l)/2;
        if (orientation(a, at(m), p) >= 0) l = m;
        else r = m;
    }
    const auto side = orientation(at(l), at(r), p);
    if (side == 0) return Location::boundary;
    return side > 0 ? Location::inside : Location::outside;
}
} // namespace cp
#endif
