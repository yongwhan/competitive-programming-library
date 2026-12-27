// SPDX-License-Identifier: MIT
#ifndef CP_CONVEX_HULL_3D_HPP
#define CP_CONVEX_HULL_3D_HPP
#include <array>
#include <cstdint>
#include <numeric>
#include <unordered_set>
#include <utility>
#include <vector>

namespace cp {
struct Point3 {
    std::int64_t x, y, z;
    Point3 operator-(Point3 p) const { return {x-p.x,y-p.y,z-p.z}; }
};

inline Point3 cross3(Point3 a, Point3 b) {
    return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};
}
inline __int128_t dot3(Point3 a, Point3 b) {
    using Wide = __int128_t;
    return Wide(a.x)*b.x + Wide(a.y)*b.y + Wide(a.z)*b.z;
}
inline __int128_t orientation3(Point3 a, Point3 b, Point3 c, Point3 d) {
    return dot3(cross3(b-a,c-a),d-a);
}

// Returns outward triangles with original indices. Empty for a flat hull.
inline std::vector<std::array<int, 3>> convex_hull_3d(const std::vector<Point3>& p) {
    const int n = int(p.size());
    if (n < 4) return {};
    std::vector<int> id(n);
    std::iota(id.begin(),id.end(),0);
    auto move_first = [&](int i, auto valid) {
        int j = i;
        while (j < n && !valid(p[id[j]])) ++j;
        if (j == n) return false;
        std::swap(id[i],id[j]);
        return true;
    };
    const auto a = p[0];
    if (!move_first(1,[&](Point3 x) { return dot3(x-a,x-a) != 0; })) return {};
    const auto u = p[id[1]]-a;
    if (!move_first(2,[&](Point3 x) {
        const auto v = cross3(u,x-a);
        return v.x || v.y || v.z;
    })) return {};
    const auto normal = cross3(u,p[id[2]]-a);
    if (!move_first(3,[&](Point3 x) { return dot3(normal,x-a) != 0; })) return {};

    using Face = std::array<int,3>;
    auto side = [&](Face f, Point3 x) { return orientation3(p[f[0]],p[f[1]],p[f[2]],x); };
    std::vector<Face> faces;
    for (int i = 0; i < 4; ++i) {
        Face f{id[(i+1)%4],id[(i+2)%4],id[(i+3)%4]};
        if (side(f,p[id[i]]) > 0) std::swap(f[0],f[1]);
        faces.push_back(f);
    }
    auto key = [](int i, int j) { return std::uint64_t(i)<<32 | std::uint32_t(j); };
    std::unordered_set<std::uint64_t> rim;
    for (int i = 4; i < n; ++i) {
        const int x = id[i];
        rim.clear();
        std::size_t keep = 0;
        for (const auto& f : faces) {
            if (side(f,p[x]) <= 0) { faces[keep++] = f; continue; }
            for (int k = 0; k < 3; ++k) {
                const int u = f[k], v = f[(k+1)%3];
                if (!rim.erase(key(v,u))) rim.insert(key(u,v));
            }
        }
        faces.resize(keep);
        for (auto e : rim) faces.push_back({int(e>>32),int(std::uint32_t(e)),x});
    }
    return faces;
}
} // namespace cp
#endif
