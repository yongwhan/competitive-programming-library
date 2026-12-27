// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <vector>

#include "geometry/rectangle_union.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t n;
    if (!(std::cin >> n)) {
        return 0;
    }
    std::vector<cp::AxisAlignedRectangle> rectangles(n);
    for (auto& rect : rectangles) {
        std::cin >> rect.left >> rect.bottom >> rect.right >> rect.top;
    }
    std::cout << cp::rectangle_union(rectangles).area << '\n';
}
