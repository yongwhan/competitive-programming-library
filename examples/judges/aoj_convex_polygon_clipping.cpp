// SPDX-License-Identifier: MIT
#include <cmath>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <vector>

#include "geometry/convex_polygon_clipping.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t n;
    if (!(std::cin >> n)) return 0;
    std::vector<cp::CirclePoint> polygon(n);
    for (auto& p : polygon) std::cin >> p.x >> p.y;
    int q;
    std::cin >> q;
    std::cout << std::fixed << std::setprecision(10);
    while (q--) {
        cp::CirclePoint a,b;
        std::cin >> a.x >> a.y >> b.x >> b.y;
        const auto clipped = cp::clip_convex_polygon(polygon,a,b);
        long double area = 0;
        for (std::size_t i = 2; i < clipped.size(); ++i) {
            const auto o = clipped.front(), u = clipped[i-1], v = clipped[i];
            area += (u.x-o.x)*(v.y-o.y)-(u.y-o.y)*(v.x-o.x);
        }
        std::cout << std::abs(area)/2 << '\n';
    }
}
