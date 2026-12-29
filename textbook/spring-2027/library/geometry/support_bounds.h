#pragma once

#include <boost/multiprecision/cpp_int.hpp>
#include <vector>

#include "convex_hull.h"

namespace cplib {

using BoundsInt = boost::multiprecision::int256_t;

struct BoundsRatio {
    BoundsInt numerator = 0;
    long long denominator = 1;
};

struct SupportBounds {
    BoundsRatio width_squared, rectangle_area;
};

// Accepts input point sets with coordinates in [-1e9, 1e9].
inline SupportBounds support_bounds(const std::vector<pt>& points) {
    auto hull = convex_hull(points);
    int n = static_cast<int>(hull.size());
    if (n < 3) return {};

    auto score = [&](pt direction, int j) { return dot(direction, hull[j]); };
    auto initial_contact = [&](pt direction) {
        int j = 0;
        for (int k = 1; k < n; ++k)
            if (score(direction, k) > score(direction, j)) j = k;
        return j;
    };
    auto advance = [&](pt direction, int& j) {
        int next = (j+1)%n;
        while (score(direction, next) > score(direction, j)) {
            j = next;
            next = (j+1)%n;
        }
    };
    auto improve = [](BoundsRatio& best, BoundsInt numerator,
                      long long denominator, bool first) {
        if (first || numerator * best.denominator < best.numerator * denominator)
            best = {numerator, denominator};
    };

    pt edge = hull[1]-hull[0];
    int right = initial_contact(edge);
    int left = initial_contact({-edge.x,-edge.y});
    int top = initial_contact({-edge.y,edge.x});
    SupportBounds best;
    for (int i = 0; i < n; ++i) {
        edge = hull[(i+1)%n]-hull[i];
        pt normal{-edge.y,edge.x};
        advance(edge, right);
        advance({-edge.x,-edge.y}, left);
        advance(normal, top);
        long long horizontal = dot(edge,hull[right]-hull[left]);
        long long vertical = dot(normal,hull[top]-hull[i]);
        long long length_squared = dot(edge,edge);
        improve(best.width_squared, BoundsInt(vertical)*vertical, length_squared, i==0);
        improve(best.rectangle_area, BoundsInt(vertical)*horizontal, length_squared, i==0);
    }
    return best;
}

}  // namespace cplib
