// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <utility>
#include <vector>

#include "geometry/convex_hull.hpp"
#include "geometry/integer_point.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t cases;
    if (!(std::cin >> cases)) {
        return 0;
    }
    for (std::size_t test = 0; test < cases; ++test) {
        std::size_t count;
        std::cin >> count;
        std::vector<cp::Point> points(count);
        for (auto& point : points) {
            std::cin >> point.x >> point.y;
        }
        const auto hull = cp::convex_hull(std::move(points));
        std::cout << hull.size() << '\n';
        for (const auto& point : hull) {
            std::cout << point.x << ' ' << point.y << '\n';
        }
    }
}
