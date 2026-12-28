// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <vector>

#include "geometry/manhattan_distance.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n;
    if (!(std::cin >> n)) return 0;
    std::vector<cp::Point> points(n);
    for (auto& point : points) std::cin >> point.x >> point.y;
    std::cout << cp::sum_manhattan_distances(points) << '\n';
}
