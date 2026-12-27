// SPDX-License-Identifier: MIT
#include <algorithm>
#include <iomanip>
#include <iostream>
#include <vector>

#include "geometry/polygon.hpp"
#include "geometry/polygon_union_area.hpp"

int main() {
    int n;
    if (!(std::cin >> n)) return 0;
    std::vector<std::vector<cp::Point>> polygons(n);
    long double paint = 0;
    for (auto& polygon : polygons) {
        int vertices;
        std::cin >> vertices;
        polygon.resize(vertices);
        for (auto& p : polygon) std::cin >> p.x >> p.y;
        auto area = cp::signed_polygon_area_twice(polygon);
        if (area < 0) {
            std::reverse(polygon.begin(),polygon.end());
            area = -area;
        }
        paint += area/2.L;
    }
    std::cout << std::fixed << std::setprecision(10)
              << paint << ' ' << cp::polygon_union_area(polygons) << '\n';
}
