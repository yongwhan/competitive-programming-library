// SPDX-License-Identifier: MIT
#include <algorithm>
#include <iostream>
#include <vector>

#include "geometry/convex_hull_3d.hpp"
#include "geometry/convex_polygon_queries.hpp"

namespace {
bool zero(cp::Point3 p) { return !p.x && !p.y && !p.z; }

bool contains_origin(const std::vector<cp::Point3>& p) {
    const auto faces = cp::convex_hull_3d(p);
    if (!faces.empty()) {
        return std::all_of(faces.begin(),faces.end(),[&](auto f) {
            return cp::orientation3(p[f[0]],p[f[1]],p[f[2]],{}) <= 0;
        });
    }
    const auto a = p.front();
    cp::Point3 u{}, normal{};
    for (auto x : p) if (!zero(x-a)) { u = x-a; break; }
    if (zero(u)) return zero(a);
    for (auto x : p) {
        normal = cp::cross3(u,x-a);
        if (!zero(normal)) break;
    }
    if (zero(normal)) {
        if (!zero(cp::cross3(u,a))) return false;
        auto coordinate = [&](cp::Point3 x) { return u.x ? x.x : u.y ? x.y : x.z; };
        bool low = false, high = false;
        for (auto x : p) {
            low |= coordinate(x) <= 0;
            high |= coordinate(x) >= 0;
        }
        return low && high;
    }
    if (cp::dot3(normal,a)) return false;
    std::vector<cp::Point> projected;
    for (auto x : p) projected.push_back(normal.x ? cp::Point{x.y,x.z} :
                                         normal.y ? cp::Point{x.x,x.z} : cp::Point{x.x,x.y});
    return cp::point_in_convex_polygon(cp::convex_hull(projected),{}) != cp::PointLocation::outside;
}
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int cases;
    if (!(std::cin >> cases)) return 0;
    for (int test = 1; test <= cases; ++test) {
        int n;
        std::cin >> n;
        std::vector<cp::Point3> p(n);
        for (auto& x : p) std::cin >> x.x >> x.y >> x.z;
        std::cout << "Case #" << test << ": " << (contains_origin(p) ? "YES" : "NO") << '\n';
    }
}
