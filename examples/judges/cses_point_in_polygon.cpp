// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <vector>

#include "geometry/polygon.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t n, queries;
    if (!(std::cin >> n >> queries)) {
        return 0;
    }
    std::vector<cp::Point> polygon(n);
    for (auto& point : polygon) {
        std::cin >> point.x >> point.y;
    }
    while (queries-- > 0) {
        cp::Point point;
        std::cin >> point.x >> point.y;
        switch (cp::point_in_polygon(polygon, point)) {
            case cp::PointLocation::inside: std::cout << "INSIDE\n"; break;
            case cp::PointLocation::boundary: std::cout << "BOUNDARY\n"; break;
            case cp::PointLocation::outside: std::cout << "OUTSIDE\n"; break;
        }
    }
}
