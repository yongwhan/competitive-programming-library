// SPDX-License-Identifier: MIT
#include <iomanip>
#include <iostream>

#include "geometry/circle_overlap_area.hpp"

int main() {
    cp::Circle a, b;
    if (!(std::cin >> a.center.x >> a.center.y >> a.radius
                   >> b.center.x >> b.center.y >> b.radius)) return 0;
    std::cout << std::fixed << std::setprecision(10) << cp::circle_overlap_area(a,b) << '\n';
}
