#pragma once
// Andrew's monotone chain convex hull, O(n log n). Returns the hull in
// counter-clockwise order. By default collinear boundary points are dropped
// (strictly convex hull). With include_collinear = true they are kept.
// For collinear input the retained points are returned once in sorted order.
// Coordinates must lie in [-1e9, 1e9].
// C++17, header-only, no I/O.
#include <algorithm>
#include <vector>

#include "point2.h"

namespace cplib {

inline std::vector<pt> convex_hull(std::vector<pt> p, bool include_collinear = false) {
    std::sort(p.begin(), p.end(), [](const pt& u, const pt& v) {
        return u.x < v.x || (u.x == v.x && u.y < v.y);
    });
    p.erase(std::unique(p.begin(), p.end()), p.end());
    int n = (int)p.size();
    if (n <= 2) return p;
    if (include_collinear && std::all_of(p.begin() + 1, p.end() - 1,
            [&](const pt& q) { return orientation(p.front(), p.back(), q) == 0; })) {
        return p;
    }
    auto bad = [&](const pt& a, const pt& b, const pt& c) {
        long long cr = cross(a, b, c);
        return include_collinear ? cr < 0 : cr <= 0;
    };
    std::vector<pt> h(2 * n);
    int k = 0;
    for (int i = 0; i < n; i++) {  // lower hull
        while (k >= 2 && bad(h[k - 2], h[k - 1], p[i])) k--;
        h[k++] = p[i];
    }
    for (int i = n - 2, t = k + 1; i >= 0; i--) {  // upper hull
        while (k >= t && bad(h[k - 2], h[k - 1], p[i])) k--;
        h[k++] = p[i];
    }
    h.resize(k - 1);
    return h;
}

// Twice the signed area of a simple polygon (positive if CCW).
inline long long area2(const std::vector<pt>& poly) {
    long long s = 0;
    int n = (int)poly.size();
    for (int i = 0; i < n; i++) s += cross(poly[i], poly[(i + 1) % n]);
    return s;
}

}  // namespace cplib
