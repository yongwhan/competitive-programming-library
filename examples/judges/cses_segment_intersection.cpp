// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>

#include "geometry/segment_intersection.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t tests;
    if (!(std::cin >> tests)) {
        return 0;
    }
    while (tests-- > 0) {
        cp::Point a, b, c, d;
        std::cin >> a.x >> a.y >> b.x >> b.y >> c.x >> c.y >> d.x >> d.y;
        std::cout << (cp::segments_intersect(a, b, c, d) ? "YES" : "NO") << '\n';
    }
}
