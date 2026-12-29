#pragma once

#include <vector>
#include "convex_hull.h"

namespace cplib {

struct Diameter {
    long long squared = 0;
    pt first, second;
};

// Integer coordinates in [-1e9, 1e9]. Empty input has no witness.
inline Diameter farthest_pair(const std::vector<pt>& pts) {
    auto hull = convex_hull(pts);
    int n = static_cast<int>(hull.size());
    if (n == 0) return {};
    Diameter best{0, hull[0], hull[0]};
    auto consider = [&](pt a, pt b) {
        long long squared = dist2(a, b);
        if (squared > best.squared) best = {squared, a, b};
    };
    if (n <= 2) {
        consider(hull.front(), hull.back());
        return best;
    }

    int opposite = 1;
    for (int i = 0; i < n; ++i) {
        pt a = hull[i], b = hull[(i+1)%n];
        auto rise = [&](int j) {
            return cross(b-a, hull[(j+1)%n]-hull[j]);
        };
        while (rise(opposite) > 0) opposite = (opposite+1)%n;

        consider(a, hull[opposite]);
        consider(b, hull[opposite]);
        if (rise(opposite) == 0) {
            pt tied = hull[(opposite+1)%n];
            consider(a, tied);
            consider(b, tied);
        }
    }
    return best;
}

inline long long diameter2(const std::vector<pt>& pts) {
    return farthest_pair(pts).squared;
}

}  // namespace cplib
