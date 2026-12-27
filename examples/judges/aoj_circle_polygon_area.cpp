// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <vector>

#include "geometry/circle_polygon_area.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n;
    long double radius;
    if (!(std::cin >> n >> radius)) return 0;
    std::vector<cp::CirclePoint> p(n);
    for (auto& q : p) std::cin >> q.x >> q.y;
    std::cout << std::fixed << std::setprecision(10)
              << cp::circle_polygon_intersection_area({{0,0},radius}, p) << '\n';
}
