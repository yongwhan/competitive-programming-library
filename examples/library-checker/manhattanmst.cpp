// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "geometry/manhattan_spanning_tree.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t size;
    if (!(std::cin >> size)) return 0;
    std::vector<cp::Point> points(size);
    for (auto& point : points) std::cin >> point.x >> point.y;
    const auto tree = cp::manhattan_spanning_tree(points);
    std::int64_t weight = 0;
    for (const auto& edge : tree) weight += edge.weight;
    std::cout << weight << '\n';
    for (const auto& edge : tree) std::cout << edge.first << ' ' << edge.second << '\n';
}
