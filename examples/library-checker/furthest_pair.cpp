// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <vector>

#include "geometry/furthest_pair.hpp"
#include "geometry/hull_diameter.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t tests;
    if (!(std::cin >> tests)) {
        return 0;
    }
    while (tests-- > 0) {
        std::size_t n;
        std::cin >> n;
        std::vector<cp::Point> points(n);
        for (auto& point : points) {
            std::cin >> point.x >> point.y;
        }
        const auto answer = cp::furthest_pair(points);
        std::cout << answer->first << ' ' << answer->second << '\n';
    }
}
