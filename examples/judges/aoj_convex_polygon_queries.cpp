// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <vector>

#include "geometry/convex_polygon_queries.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n;
    if (!(std::cin >> n)) return 0;
    std::vector<cp::Point> polygon(n);
    for (auto& p : polygon) std::cin >> p.x >> p.y;
    bool positive = false, negative = false;
    for (std::size_t i = 0; i < n; ++i) {
        const auto turn = cp::orientation(polygon[i], polygon[(i+1)%n], polygon[(i+2)%n]);
        positive |= turn > 0;
        negative |= turn < 0;
    }
    const bool convex = !positive || !negative;
    if (convex) polygon = cp::convex_hull(polygon);
    std::size_t q;
    std::cin >> q;
    while (q--) {
        cp::Point p;
        std::cin >> p.x >> p.y;
        const auto location = convex ? cp::point_in_convex_polygon(polygon, p)
                                     : cp::point_in_polygon(polygon, p);
        using Location = cp::PointLocation;
        std::cout << (location == Location::outside ? 0 : location == Location::boundary ? 1 : 2) << '\n';
    }
}
