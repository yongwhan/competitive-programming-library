// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "graphs/minimum_spanning_forest.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t vertices, edge_count;
    if (!(std::cin >> vertices >> edge_count)) {
        return 0;
    }
    std::vector<cp::UndirectedWeightedEdge> edges(edge_count);
    for (auto& edge : edges) {
        std::cin >> edge.first >> edge.second >> edge.weight;
    }
    const auto tree = cp::minimum_spanning_forest(vertices, edges);
    std::int64_t cost = 0;
    for (const auto edge : tree.edge_indices) {
        cost += edges[edge].weight;
    }
    std::cout << cost << '\n';
    for (std::size_t i = 0; i < tree.edge_indices.size(); ++i) {
        if (i != 0) {
            std::cout << ' ';
        }
        std::cout << tree.edge_indices[i];
    }
    std::cout << '\n';
}
