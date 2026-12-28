#pragma once
// 2D integer point primitives: cross/dot, orientation, segment intersection.
// Three-point predicates and squared distances are exact for input
// coordinates in [-1e9, 1e9]. For raw vector operations bound each
// intermediate separately. C++17, header-only, no I/O.
#include <cstdint>

namespace cplib {

struct pt {
    long long x = 0, y = 0;
    pt() = default;
    pt(long long x_, long long y_) : x(x_), y(y_) {}
    pt operator+(const pt& o) const { return pt(x + o.x, y + o.y); }
    pt operator-(const pt& o) const { return pt(x - o.x, y - o.y); }
    pt operator*(long long k) const { return pt(x * k, y * k); }
    bool operator==(const pt& o) const { return x == o.x && y == o.y; }
    bool operator!=(const pt& o) const { return !(*this == o); }
};

inline long long cross(const pt& a, const pt& b) { return a.x * b.y - a.y * b.x; }
inline long long dot(const pt& a, const pt& b) { return a.x * b.x + a.y * b.y; }
inline long long cross(const pt& o, const pt& a, const pt& b) { return cross(a - o, b - o); }
inline long long dist2(const pt& a, const pt& b) { pt d = a - b; return dot(d, d); }

inline int sgn(long long v) { return (v > 0) - (v < 0); }

// +1 if a->b->c turns counter-clockwise, -1 clockwise, 0 collinear.
inline int orientation(const pt& a, const pt& b, const pt& c) { return sgn(cross(a, b, c)); }

// p lies on the closed segment [a, b] (a == b allowed).
inline bool on_segment(const pt& a, const pt& b, const pt& p) {
    return cross(a, b, p) == 0 && dot(p - a, p - b) <= 0;
}

// Closed segments [a,b] and [c,d] share at least one point.
// Handles collinear overlap and degenerate (point) segments.
inline bool seg_intersect(const pt& a, const pt& b, const pt& c, const pt& d) {
    long long d1 = cross(c, d, a), d2 = cross(c, d, b);
    long long d3 = cross(a, b, c), d4 = cross(a, b, d);
    if (sgn(d1) * sgn(d2) < 0 && sgn(d3) * sgn(d4) < 0) return true;
    if (on_segment(c, d, a) || on_segment(c, d, b)) return true;
    if (on_segment(a, b, c) || on_segment(a, b, d)) return true;
    return false;
}

}  // namespace cplib
