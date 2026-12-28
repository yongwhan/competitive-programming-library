// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "graphs/shortest_paths.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t cities, flights;
    if (!(std::cin >> cities >> flights)) return 0;
    std::vector<std::vector<cp::WeightedEdge>> graph(cities);
    for (std::size_t i = 0; i < flights; ++i) {
        std::size_t from, to;
        std::uint64_t cost;
        std::cin >> from >> to >> cost;
        graph[from - 1].push_back({to - 1, cost});
    }
    const auto distance = cp::shortest_paths(graph, 0);
    for (std::size_t i = 0; i < cities; ++i) {
        std::cout << *distance[i] << (i + 1 == cities ? '\n' : ' ');
    }
}
