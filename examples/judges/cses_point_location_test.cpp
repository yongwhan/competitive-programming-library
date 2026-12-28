// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>

#include "geometry/integer_point.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t count;
    if (!(std::cin >> count)) return 0;
    while (count--) {
        cp::Point a, b, p;
        std::cin >> a.x >> a.y >> b.x >> b.y >> p.x >> p.y;
        const auto turn = cp::orientation(a, b, p);
        std::cout << (turn > 0 ? "LEFT" : turn < 0 ? "RIGHT" : "TOUCH") << '\n';
    }
}
