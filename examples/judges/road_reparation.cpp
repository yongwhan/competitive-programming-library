// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "graphs/minimum_spanning_forest.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t vertices, count;
    if (!(std::cin >> vertices >> count)) {
        return 0;
    }
    std::vector<cp::UndirectedWeightedEdge> roads(count);
    for (auto& road : roads) {
        std::cin >> road.first >> road.second >> road.weight;
        --road.first;
        --road.second;
    }
    const auto forest = cp::minimum_spanning_forest(vertices, roads);
    if (forest.components != 1) {
        std::cout << "IMPOSSIBLE\n";
        return 0;
    }
    std::int64_t cost = 0;
    for (const auto index : forest.edge_indices) {
        cost += roads[index].weight;
    }
    std::cout << cost << '\n';
}
