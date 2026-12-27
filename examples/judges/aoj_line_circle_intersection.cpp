// SPDX-License-Identifier: MIT
#include <iomanip>
#include <iostream>
#include <tuple>
#include <utility>

#include "geometry/line_circle_intersection.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    cp::Circle c;
    int q;
    if (!(std::cin >> c.center.x >> c.center.y >> c.radius >> q)) return 0;
    std::cout << std::fixed << std::setprecision(12);
    while (q--) {
        cp::CirclePoint a, b;
        std::cin >> a.x >> a.y >> b.x >> b.y;
        const auto result = cp::intersect_line_circle(c,a,b);
        if (result.count == 0) return 1;
        auto [p,r] = result.points;
        if (std::tie(r.x,r.y) < std::tie(p.x,p.y)) std::swap(p,r);
        std::cout << p.x << ' ' << p.y << ' ' << r.x << ' ' << r.y << '\n';
    }
}
