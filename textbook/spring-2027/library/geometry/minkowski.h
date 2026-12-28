#pragma once

#include <algorithm>
#include <cstddef>
#include <cmath>
#include <vector>
#include "point2.h"

namespace cplib {

using GeoWide = __int128;
inline GeoWide wide_cross(pt a, pt b) {
    return GeoWide(a.x)*b.y - GeoWide(a.y)*b.x;
}
inline GeoWide wide_dot(pt a, pt b) {
    return GeoWide(a.x)*b.x + GeoWide(a.y)*b.y;
}

// Strict CCW hulls (also accepts sets of 0, 1, or 2 vertices).
// Input coordinates in [-1e9, 1e9]. Output coordinates may be twice as large.
inline std::vector<pt> minkowski_sum(std::vector<pt> p, std::vector<pt> q) {
    if (p.empty() || q.empty()) return {};
    auto edges = [](std::vector<pt>& polygon) {
        auto first = std::min_element(polygon.begin(), polygon.end(), [](pt a, pt b) {
            return a.y < b.y || (a.y == b.y && a.x < b.x);
        });
        std::rotate(polygon.begin(), first, polygon.end());
        std::vector<pt> result;
        if (polygon.size() > 1)
            for (std::size_t i = 0; i < polygon.size(); ++i)
                result.push_back(polygon[(i+1)%polygon.size()]-polygon[i]);
        return result;
    };
    auto a = edges(p), b = edges(q);
    auto half = [](pt v) { return v.y < 0 || (v.y == 0 && v.x < 0); };
    auto less = [&](pt u, pt v) {
        if (half(u) != half(v)) return half(u) < half(v);
        return wide_cross(u,v) > 0;
    };

    std::vector<pt> result{p.front()+q.front()};
    std::size_t i = 0, j = 0;
    while (i < a.size() || j < b.size()) {
        pt step;
        if (j == b.size() || (i < a.size() && less(a[i],b[j]))) step = a[i++];
        else if (i == a.size() || less(b[j],a[i])) step = b[j++];
        else step = a[i++]+b[j++];
        result.push_back(result.back()+step);
    }
    if (result.size() > 1) result.pop_back();
    return result;
}

struct PolygonDistances {
    long double minimum;
    GeoWide maximum_squared;
};

// Nonempty hulls satisfying minkowski_sum's contract.
inline PolygonDistances polygon_distances(const std::vector<pt>& p,
                                          std::vector<pt> q) {
    for (pt& v : q) v = {-v.x,-v.y};
    auto difference = minkowski_sum(p,q);
    GeoWide farthest = 0;
    for (pt v : difference) farthest = std::max(farthest,wide_dot(v,v));

    long double closest = static_cast<long double>(farthest);
    bool contains_origin = difference.size() >= 3;
    for (std::size_t i = 0; i < difference.size(); ++i) {
        pt a = difference[i], b = difference[(i+1)%difference.size()], e = b-a;
        GeoWide signed_area = wide_cross(a,b);
        if (signed_area < 0) contains_origin = false;
        GeoWide numerator = -wide_dot(a,e), denominator = wide_dot(e,e);
        long double distance_squared;
        if (numerator <= 0) distance_squared = static_cast<long double>(wide_dot(a,a));
        else if (numerator >= denominator) distance_squared = static_cast<long double>(wide_dot(b,b));
        else {
            long double area = static_cast<long double>(signed_area);
            distance_squared = area*area/static_cast<long double>(denominator);
        }
        closest = std::min(closest,distance_squared);
    }
    return {contains_origin ? 0 : std::sqrt(closest),farthest};
}

}  // namespace cplib
