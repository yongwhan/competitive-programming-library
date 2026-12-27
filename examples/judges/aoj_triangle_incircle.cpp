// SPDX-License-Identifier: MIT
#include <iomanip>
#include <iostream>

#include "geometry/triangle_incircle.hpp"

int main() {
    cp::CirclePoint a, b, c;
    if (!(std::cin >> a.x >> a.y >> b.x >> b.y >> c.x >> c.y)) return 0;
    const auto result = cp::triangle_incircle(a,b,c);
    if (!result) return 1;
    std::cout << std::fixed << std::setprecision(12)
              << result->center.x << ' ' << result->center.y << ' ' << result->radius << '\n';
}
