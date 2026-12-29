// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstddef>
#include <iostream>
#include <vector>

#include "geometry/integer_point.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n;
    if (!(std::cin >> n)) return 0;
    std::vector<cp::Point> points(n);
    for (auto& [x, y] : points) std::cin >> x >> y;

    const auto sector = [](cp::Point point) {
        if (point.y < 0) return 0;
        if (point.y == 0 && point.x >= 0) return 1;  // Includes the origin.
        return 2;
    };
    std::sort(points.begin(), points.end(), [&](cp::Point a, cp::Point b) {
        const auto first = sector(a), second = sector(b);
        if (first != second) return first < second;
        const auto cross = cp::orientation({0, 0}, a, b);
        return cross != 0 ? cross > 0 : a < b;
    });
    for (const auto& [x, y] : points) std::cout << x << ' ' << y << '\n';
}
