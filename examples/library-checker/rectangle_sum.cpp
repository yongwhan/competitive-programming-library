// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <utility>
#include <vector>

#include "geometry/static_rectangle_sum.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t n, q;
    if (!(std::cin >> n >> q)) {
        return 0;
    }
    std::vector<cp::WeightedPoint> points(n);
    std::vector<cp::RectangleSumQuery> queries(q);
    for (auto& point : points) {
        std::cin >> point.x >> point.y >> point.weight;
    }
    for (auto& rect : queries) {
        std::cin >> rect.left >> rect.bottom >> rect.right >> rect.top;
    }
    for (const auto result : cp::static_rectangle_sums(std::move(points), queries)) {
        std::cout << result << '\n';
    }
}
