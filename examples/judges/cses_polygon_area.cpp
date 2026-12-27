// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <vector>

#include "geometry/polygon.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t n;
    if (!(std::cin >> n)) {
        return 0;
    }
    std::vector<cp::Point> polygon(n);
    for (auto& point : polygon) {
        std::cin >> point.x >> point.y;
    }
    const auto twice = cp::signed_polygon_area_twice(polygon);
    std::cout << (twice < 0 ? -twice : twice) << '\n';
}
