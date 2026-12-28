// SPDX-License-Identifier: MIT
#include <cmath>
#include <iomanip>
#include <iostream>
#include <utility>
#include <vector>
#include "geometry/closest_points.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t count;
    if (!(std::cin >> count)) {
        return 0;
    }
    constexpr long double scale = 1'000'000;
    std::vector<cp::Point> points(count);
    for (auto& point : points) {
        long double x, y;
        std::cin >> x >> y;
        point = {std::llround(x * scale), std::llround(y * scale)};
    }
    const auto [a, b] = cp::closest_points(std::move(points));
    const auto distance = std::sqrt(static_cast<long double>(cp::squared_distance(a, b)));
    std::cout << std::fixed << std::setprecision(9) << distance / scale << '\n';
}
