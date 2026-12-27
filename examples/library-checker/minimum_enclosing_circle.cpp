// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <vector>

#include "geometry/minimum_enclosing_circle.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n;
    if (!(std::cin >> n)) return 0;
    std::vector<cp::Point> points(n);
    for (auto& p : points) std::cin >> p.x >> p.y;
    const auto circle = cp::minimum_enclosing_circle(points);
    for (auto p : points) std::cout << (circle.side(p) == 0 ? '1' : '0');
    std::cout << '\n';
}
