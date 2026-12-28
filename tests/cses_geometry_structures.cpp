// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <random>
#include <set>
#include <string>
#include <vector>

#include "geometry/manhattan_distance.hpp"
#include "geometry/orthogonal_path.hpp"

void test_manhattan_distance() {
    cp::ManhattanBounds empty;
    assert(empty.diameter() == 0 && cp::sum_manhattan_distances({}) == "0");
    std::mt19937 rng(4417);
    for (int trial = 0; trial < 180; ++trial) {
        cp::ManhattanBounds bounds;
        std::vector<cp::Point> points;
        std::int64_t sum = 0, diameter = 0;
        for (std::size_t i = 0, count = 1 + rng() % 35; i < count; ++i) {
            const cp::Point next{static_cast<int>(rng() % 100) - 50,
                                 static_cast<int>(rng() % 100) - 50};
            for (const auto point : points) {
                const auto distance = std::abs(next.x - point.x) + std::abs(next.y - point.y);
                diameter = std::max(diameter, distance);
                sum += distance;
            }
            points.push_back(next);
            bounds.add(next);
            assert(bounds.diameter() == diameter);
        }
        assert(cp::sum_manhattan_distances(points) == std::to_string(sum));
    }
    constexpr std::int64_t edge = 1'000'000'000;
    std::vector<cp::Point> extremes(100'000, {-edge, -edge});
    extremes.resize(200'000, {edge, edge});
    assert(cp::sum_manhattan_distances(extremes) == "40000000000000000000");
}

void test_orthogonal_path() {
    assert(cp::orthogonal_path_before_repeat({}) == 0);
    assert(cp::orthogonal_path_before_repeat({{7, 5}}) == 0);
    assert(cp::orthogonal_path_before_repeat({{0, 0}, {9, 0}, {0, 0}}) == 9);
    assert(cp::orthogonal_path_before_repeat({{0, 0}, {0, -6}, {0, -3}}) == 6);
    assert(cp::orthogonal_path_before_repeat({{0, 0}, {6, 0}, {6, 4}, {3, 4}, {3, -2}, {3, 0}}) == 17);
    assert(cp::orthogonal_path_before_repeat({{0, 0}, {4, 0}, {4, 2}, {0, 2}, {0, 0}}) == 12);
    assert(cp::orthogonal_path_before_repeat({{0, 0}, {6, 0}, {6, 4}, {8, 4}, {8, 0}, {3, 0}}) == 18);

    std::mt19937 rng(4418);
    constexpr cp::Point directions[] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
    for (int trial = 0; trial < 700; ++trial) {
        cp::Point point{7, -3};
        std::vector<cp::Point> vertices{point};
        std::set<cp::Point> seen{point};
        std::int64_t expected = 0;
        bool repeat = false;
        cp::Point previous{0, 0};
        for (int move = 0; move < 35; ++move) {
            const auto direction = directions[rng() % 4];
            if (direction.x == -previous.x && direction.y == -previous.y) repeat = true;
            previous = direction;
            const auto length = 1 + static_cast<int>(rng() % 8);
            for (int step = 0; step < length; ++step) {
                point.x += direction.x;
                point.y += direction.y;
                if (!repeat) {
                    ++expected;
                    repeat = !seen.insert(point).second;
                }
            }
            vertices.push_back(point);
        }
        assert(cp::orthogonal_path_before_repeat(vertices) == expected);
    }
}

int main() {
    test_manhattan_distance();
    test_orthogonal_path();
}
