#pragma once
// Incremental 3D convex hull, O(n^2). Returns triangular faces with outward
// orientation (every other hull point on the non-positive side). Returns {}
// for degenerate input (fewer than 4 points, or all points collinear /
// coplanar). Exact when used with small integer coordinates stored in
// doubles; eps guards float noise otherwise.
// C++17, header-only, no I/O.
#include <algorithm>
#include <cmath>
#include <utility>
#include <vector>

#include "point3.h"

namespace cplib {

struct Face3 {
    int a, b, c;
};

inline std::vector<Face3> hull3d(const std::vector<P3<double>>& p, double eps = 1e-9) {
    int n = (int)p.size();
    if (n < 4) return {};
    auto vol = [&](int a, int b, int c, int d) {
        return dot(cross(p[b] - p[a], p[c] - p[a]), p[d] - p[a]);
    };
    // initial non-degenerate tetrahedron a, b, c, d
    int a = 0, b = -1, c = -1, d = -1;
    for (int i = 1; i < n && b < 0; i++)
        if (norm2(p[i] - p[a]) > eps) b = i;
    if (b < 0) return {};
    for (int i = 0; i < n && c < 0; i++)
        if (norm2(cross(p[b] - p[a], p[i] - p[a])) > eps) c = i;
    if (c < 0) return {};
    for (int i = 0; i < n && d < 0; i++)
        if (std::abs(vol(a, b, c, i)) > eps) d = i;
    if (d < 0) return {};

    P3<double> q = (p[a] + p[b] + p[c] + p[d]) * 0.25;  // strictly interior
    auto add_face = [&](std::vector<Face3>& fs, int x, int y, int z) {
        // orient so the interior point is on the negative side (outward normal)
        if (dot(cross(p[y] - p[x], p[z] - p[x]), q - p[x]) > 0) std::swap(y, z);
        fs.push_back({x, y, z});
    };

    std::vector<Face3> faces;
    add_face(faces, a, b, c);
    add_face(faces, a, b, d);
    add_face(faces, a, c, d);
    add_face(faces, b, c, d);

    for (int i = 0; i < n; i++) {
        if (i == a || i == b || i == c || i == d) continue;
        std::vector<Face3> keep;
        std::vector<std::pair<int, int>> edges;  // directed edges of visible faces
        for (const Face3& f : faces) {
            if (vol(f.a, f.b, f.c, i) > eps) {
                edges.push_back({f.a, f.b});
                edges.push_back({f.b, f.c});
                edges.push_back({f.c, f.a});
            } else {
                keep.push_back(f);
            }
        }
        if (edges.empty()) continue;  // point inside (or on) current hull
        std::sort(edges.begin(), edges.end());
        for (const auto& e : edges)  // horizon = edges whose reverse is not visible
            if (!std::binary_search(edges.begin(), edges.end(),
                                    std::make_pair(e.second, e.first)))
                add_face(keep, e.first, e.second, i);
        faces.swap(keep);
    }
    return faces;
}

inline double hull_surface_area(const std::vector<P3<double>>& p,
                                const std::vector<Face3>& faces) {
    double s = 0;
    for (const Face3& f : faces)
        s += norm(cross(p[f.b] - p[f.a], p[f.c] - p[f.a])) * 0.5;
    return s;
}

// Volume via the divergence theorem over the outward-oriented faces.
inline double hull_volume(const std::vector<P3<double>>& p,
                          const std::vector<Face3>& faces) {
    double v = 0;
    for (const Face3& f : faces) v += triple(p[f.a], p[f.b], p[f.c]);
    return v / 6.0;
}

}  // namespace cplib
