#pragma once

#include <cstddef>
#include <vector>
#include "point2.h"

namespace cplib {

enum class Location { outside, boundary, inside };

// Strict CCW hull, with empty, singleton and segment inputs also defined.
// All coordinates, including the query, have magnitude at most 1e9.
inline Location convex_location(const std::vector<pt>& hull, pt query) {
    using L = Location;
    std::size_t n = hull.size();
    if (n == 0) return L::outside;
    if (n == 1) return hull[0] == query ? L::boundary : L::outside;
    if (n == 2) return on_segment(hull[0],hull[1],query) ? L::boundary : L::outside;

    pt anchor = hull[0];
    int first = orientation(anchor,hull[1],query);
    int last = orientation(anchor,hull.back(),query);
    if (first < 0 || last > 0) return L::outside;
    if (first == 0) return on_segment(anchor,hull[1],query) ? L::boundary : L::outside;
    if (last == 0) return on_segment(anchor,hull.back(),query) ? L::boundary : L::outside;

    std::size_t lo = 1, hi = n-1;
    while (hi-lo > 1) {
        auto mid = lo+(hi-lo)/2;
        if (orientation(anchor,hull[mid],query) >= 0) lo = mid;
        else hi = mid;
    }
    int side = orientation(hull[lo],hull[hi],query);
    if (side < 0) return L::outside;
    return side == 0 ? L::boundary : L::inside;
}

}  // namespace cplib
