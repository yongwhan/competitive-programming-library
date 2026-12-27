// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cmath>
#include <limits>
#include <random>
#include <stdexcept>
#include <vector>

// Compare the rendered numerical implementation against maintained exact support tests.
#define cp exact_cp
#include "geometry/minimum_enclosing_circle.hpp"
#undef cp

void check_circle(const std::vector<exact_cp::Point>& input, unsigned seed) {
    std::vector<cp::Z> points;
    for (auto p : input) points.emplace_back(p.x, p.y);
    auto [center, radius] = cp::mec(points, seed);
    auto exact = exact_cp::minimum_enclosing_circle(input, seed);
    auto [x, y] = exact.center();
    auto tolerance = std::max(1.L, exact.radius()) * 1e-8L
                   + 4 * std::numeric_limits<long double>::epsilon() * std::max(std::abs(x), std::abs(y));
    if (!(std::abs(radius - exact.radius()) <= tolerance
          && std::abs(center - cp::Z(x, y)) <= tolerance)) {
        throw std::runtime_error("printed minimum circle differs from the exact support oracle");
    }
    for (auto point : points) {
        if (!(std::abs(center - point) <= radius + tolerance)) {
            throw std::runtime_error("printed minimum circle misses an input point");
        }
    }
}

int main() {
    check_circle({}, 1);
    check_circle({{42, -15}, {42, -15}}, 2);
    check_circle({{-1000000000, -1000000000}, {0, 0}, {1000000000, 1000000000}}, 3);
    check_circle({{-1000000000, -999999999}, {999999999, 1000000000}, {0, 0}}, 4);
    check_circle({{1, 0}, {-1, 0}, {0, 1}, {0, -1}}, 5);
    check_circle({{0, 0}, {4, 0}, {2, 4}, {2, 1}}, 6);
    check_circle({{999999990, 999999990}, {999999994, 999999991}, {999999991, 999999994}}, 7);
    for (unsigned mask = 1; mask < 1U << 9; ++mask) {
        std::vector<exact_cp::Point> points;
        for (int i = 0; i < 9; ++i) {
            if (mask & (1U << i)) points.push_back({999999990 + i / 3, -999999990 + i % 3});
        }
        check_circle(points, mask);
    }
    std::mt19937 random(1946);
    for (int trial = 0; trial < 1000; ++trial) {
        std::vector<exact_cp::Point> points(1 + random() % 40);
        const int limit = trial % 2 == 0 ? 17 : 1000000000;
        for (auto& p : points) {
            p.x = static_cast<int>(random() % (2 * limit)) - limit;
            p.y = static_cast<int>(random() % (2 * limit)) - limit;
            if (trial % 3 == 0) p.y = p.x / 2 + trial % 2;
        }
        check_circle(points, random());
    }
}
