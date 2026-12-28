// SPDX-License-Identifier: MIT
#include <iomanip>
#include <iostream>
#include <vector>

#include "geometry/convex_polygon_distance.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int q;
    if (!(std::cin >> q)) return 0;
    std::cout << std::fixed << std::setprecision(12);
    while (q--) {
        cp::Point a, b, c, d;
        std::cin >> a.x >> a.y >> b.x >> b.y >> c.x >> c.y >> d.x >> d.y;
        const std::vector<cp::Point> first = a == b ? std::vector<cp::Point>{a} : std::vector<cp::Point>{a,b};
        const std::vector<cp::Point> second = c == d ? std::vector<cp::Point>{c} : std::vector<cp::Point>{c,d};
        std::cout << cp::convex_polygon_distance(first,second) << '\n';
    }
}
