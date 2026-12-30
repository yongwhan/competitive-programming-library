// SPDX-License-Identifier: MIT
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <limits>
#include <random>
#include <vector>

#include "data-structures/disjoint_set.hpp"
#include "geometry/manhattan_spanning_tree.hpp"

static std::int64_t distance(cp::Point a, cp::Point b) {
    return std::abs(a.x - b.x) + std::abs(a.y - b.y);
}

static void test_manhattan_spanning_tree(const std::vector<cp::Point>& points) {
    const auto size = points.size();
    const auto tree = cp::manhattan_spanning_tree(points);
    assert(tree.size() == (size == 0 ? 0u : size - 1));
    if (size == 0) return;
    std::int64_t actual = 0;
    cp::DisjointSet joined(size);
    for (const auto edge : tree) {
        assert(edge.first < size && edge.second < size);
        assert(joined.unite(edge.first, edge.second));
        assert(edge.weight == distance(points[edge.first], points[edge.second]));
        actual += edge.weight;
    }

    std::int64_t expected = 0;
    std::vector<bool> used(size);
    std::vector<std::int64_t> closest(size, std::numeric_limits<std::int64_t>::max());
    closest[0] = 0;
    for (std::size_t step = 0; step < size; ++step) {
        std::size_t next = size;
        for (std::size_t i = 0; i < size; ++i) {
            if (!used[i] && (next == size || closest[i] < closest[next])) next = i;
        }
        expected += closest[next];
        used[next] = true;
        for (std::size_t i = 0; i < size; ++i) {
            closest[i] = std::min(closest[i], distance(points[i], points[next]));
        }
    }
    assert(actual == expected);
}

int main() {
    test_manhattan_spanning_tree({});
    test_manhattan_spanning_tree({{5, 5}});
    test_manhattan_spanning_tree({{0, 0}, {0, 0}, {0, 1}, {1, 0}, {1, 1}, {-1, 1}, {-1, 0}});
    test_manhattan_spanning_tree({{-1'000'000'000, -1'000'000'000}, {1'000'000'000, 1'000'000'000}});
    std::mt19937 rng(4105);
    std::uniform_int_distribution<std::int64_t> coordinate(-9, 9);
    for (std::size_t test = 0; test < 1000; ++test) {
        std::vector<cp::Point> points(1 + test % 35);
        for (auto& point : points) {
            const auto x = coordinate(rng), y = coordinate(rng);
            point = {x, test % 3 == 0 ? x : y};
        }
        test_manhattan_spanning_tree(points);
    }
}
