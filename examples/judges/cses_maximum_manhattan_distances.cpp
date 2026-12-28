// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>

#include "geometry/manhattan_distance.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n;
    if (!(std::cin >> n)) return 0;
    cp::ManhattanBounds bounds;
    while (n--) {
        cp::Point point;
        std::cin >> point.x >> point.y;
        bounds.add(point);
        std::cout << bounds.diameter() << '\n';
    }
}
