// SPDX-License-Identifier: MIT
#include <algorithm>
#include <iomanip>
#include <iostream>
#include <tuple>

#include "geometry/circle_tangents.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    cp::Circle a,b;
    if (!(std::cin >> a.center.x >> a.center.y >> a.radius
                   >> b.center.x >> b.center.y >> b.radius)) return 0;
    auto tangents = cp::circle_tangents(a,b);
    std::sort(tangents.lines.begin(), tangents.lines.end(), [](auto u, auto v) {
        return std::tie(u.first.x,u.first.y) < std::tie(v.first.x,v.first.y);
    });
    std::cout << std::fixed << std::setprecision(10);
    for (const auto& line : tangents.lines)
        std::cout << line.first.x << ' ' << line.first.y << '\n';
}
