// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <numeric>
#include <vector>

#include "geometry/polygon.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n;
    if (!(std::cin >> n)) return 0;
    std::vector<cp::Point> points(n);
    for (auto& point : points) std::cin >> point.x >> point.y;

    std::int64_t boundary = 0;
    auto previous = points.back();
    for (const auto point : points) {
        boundary += std::gcd(point.x - previous.x, point.y - previous.y);
        previous = point;
    }
    const auto twice_area = std::abs(cp::signed_polygon_area_twice(points));
    std::cout << (twice_area - boundary) / 2 + 1 << ' ' << boundary << '\n';
}
