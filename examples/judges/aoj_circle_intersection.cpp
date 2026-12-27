// SPDX-License-Identifier: MIT
#include <iomanip>
#include <iostream>
#include <utility>

#include "geometry/circle_intersection.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    cp::Circle a, b;
    if (!(std::cin >> a.center.x >> a.center.y >> a.radius
                   >> b.center.x >> b.center.y >> b.radius)) return 0;
    const auto hit = cp::intersect_circles(a,b);
    if (hit.count <= 0) return 1;
    auto [p,q] = hit.points;
    if (p.x > q.x || (p.x == q.x && p.y > q.y)) std::swap(p,q);
    std::cout << std::fixed << std::setprecision(10)
              << p.x << ' ' << p.y << ' ' << q.x << ' ' << q.y << '\n';
}
