// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "geometry/orthogonal_intersections.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t n;
    if (!(std::cin >> n)) {
        return 0;
    }
    std::vector<cp::HorizontalSegment> horizontal;
    std::vector<cp::VerticalSegment> vertical;
    for (std::size_t i = 0; i < n; ++i) {
        std::int64_t x1, y1, x2, y2;
        std::cin >> x1 >> y1 >> x2 >> y2;
        if (y1 == y2) {
            horizontal.push_back({x1, x2, y1});
        } else {
            vertical.push_back({x1, y1, y2});
        }
    }
    std::cout << cp::count_orthogonal_intersections(horizontal, vertical) << '\n';
}
