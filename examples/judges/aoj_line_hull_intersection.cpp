// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <utility>
#include <vector>

#include "geometry/line_hull_intersection.hpp"

namespace {
struct Position { long double x, y; };
Position at(cp::Point p) { return {p.x * 1.L, p.y * 1.L}; }
long double cross(Position a, Position b) { return a.x*b.y - a.y*b.x; }

Position intersection(cp::Point a, cp::Point b, cp::Point p, cp::Point q) {
    const auto s = static_cast<long double>(cp::orientation(a,b,p));
    const auto t = s / (s-cp::orientation(a,b,q));
    return {p.x + t*(q.x-p.x), p.y + t*(q.y-p.y)};
}
} // namespace

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n;
    if (!(std::cin >> n)) return 0;
    std::vector<cp::Point> points(n);
    for (auto& p : points) std::cin >> p.x >> p.y;
    cp::LineHull hull(cp::convex_hull(std::move(points)));
    const auto& h = hull.vertices();
    n = h.size();
    std::vector<long double> prefix(2*n+1);
    for (std::size_t i = 0; i < 2*n; ++i)
        prefix[i+1] = prefix[i] + cross(at(h[i%n]), at(h[(i+1)%n]));

    std::size_t q;
    std::cin >> q;
    std::cout << std::fixed << std::setprecision(10);
    while (q--) {
        cp::Point a,b;
        std::cin >> a.x >> a.y >> b.x >> b.y;
        const auto hit = hull.intersect(a,b);
        long double twice_area = hit.whole_left ? prefix[n] : 0;
        if (hit.kind == cp::LineHullKind::crossing) {
            const auto i = hit.first, j = hit.second + (hit.second < i ? n : 0);
            const auto p = intersection(a,b,h[i],h[(i+1)%n]);
            const auto r = intersection(a,b,h[j%n],h[(j+1)%n]);
            twice_area = prefix[j]-prefix[i+1] + cross(p,at(h[(i+1)%n]))
                       + cross(at(h[j%n]),r) + cross(r,p);
        }
        std::cout << twice_area/2 << '\n';
    }
}
