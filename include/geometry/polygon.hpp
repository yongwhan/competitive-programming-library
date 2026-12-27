// SPDX-License-Identifier: MIT
#ifndef CP_POLYGON_HPP
#define CP_POLYGON_HPP

#include <cstddef>
#include <cstdint>
#include <limits>
#include <vector>

#include "geometry/segment_intersection.hpp"

namespace cp {

enum class PointLocation { outside, boundary, inside };

// The polygon is simple and coordinates follow the cp::Point bounds.
inline PointLocation point_in_polygon(const std::vector<Point>& vertices, Point p) {
    if (vertices.empty()) {
        return PointLocation::outside;
    }
    bool inside = false;
    for (std::size_t i = 0, j = vertices.size() - 1; i < vertices.size(); j = i++) {
        const auto a = vertices[j];
        const auto b = vertices[i];
        const auto side = orientation(a, b, p);
        if (side == 0 && point_on_segment(p, a, b)) {
            return PointLocation::boundary;
        }
        if ((a.y > p.y) != (b.y > p.y) && (side > 0) == (b.y > a.y)) {
            inside = !inside;
        }
    }
    return inside ? PointLocation::inside : PointLocation::outside;
}

// Positive for counterclockwise input. A simple polygon fits inside its bounding box.
inline std::int64_t signed_polygon_area_twice(const std::vector<Point>& vertices) {
    if (vertices.empty()) {
        return 0;
    }
    std::uint64_t sum = 0;
    for (std::size_t i = 0, j = vertices.size() - 1; i < vertices.size(); j = i++) {
        const auto a = vertices[j];
        const auto b = vertices[i];
        // Accumulate modulo 2^64 so cancellation can occur after a large intermediate sum.
        sum += static_cast<std::uint64_t>(a.x * b.y - a.y * b.x);
    }
    constexpr auto signed_max = std::numeric_limits<std::int64_t>::max();
    if (sum <= static_cast<std::uint64_t>(signed_max)) {
        return static_cast<std::int64_t>(sum);
    }
    return -1 - static_cast<std::int64_t>(~sum);
}

}  // namespace cp
#endif
