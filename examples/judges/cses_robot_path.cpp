// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "geometry/orthogonal_path.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n;
    if (!(std::cin >> n)) return 0;
    std::vector<cp::Point> vertices(n + 1);
    for (std::size_t i = 1; i <= n; ++i) {
        char direction;
        std::int64_t distance;
        std::cin >> direction >> distance;
        auto point = vertices[i - 1];
        if (direction == 'U') point.y += distance;
        if (direction == 'D') point.y -= distance;
        if (direction == 'L') point.x -= distance;
        if (direction == 'R') point.x += distance;
        vertices[i] = point;
    }
    std::cout << cp::orthogonal_path_before_repeat(vertices) << '\n';
}
