// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <utility>
#include <vector>

#include "geometry/convex_hull.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n;
    if (!(std::cin >> n)) return 0;
    std::vector<cp::Point> points(n);
    for (auto& point : points) std::cin >> point.x >> point.y;
    const auto hull = cp::convex_hull_boundary(std::move(points));
    std::cout << hull.size() << '\n';
    for (const auto point : hull) std::cout << point.x << ' ' << point.y << '\n';
}
