// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <limits>
#include <vector>

#include "graphs/shortest_paths.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t cities, flights;
    if (!(std::cin >> cities >> flights)) return 0;
    std::vector<std::vector<cp::WeightedEdge>> graph(cities), reverse(cities);
    for (std::size_t i = 0; i < flights; ++i) {
        std::size_t from, to;
        std::uint64_t cost;
        std::cin >> from >> to >> cost;
        graph[from - 1].push_back({to - 1, cost});
        reverse[to - 1].push_back({from - 1, cost});
    }
    const auto prefix = cp::shortest_paths(graph, 0);
    const auto suffix = cp::shortest_paths(reverse, cities - 1);
    auto cheapest = std::numeric_limits<std::uint64_t>::max();
    for (std::size_t from = 0; from < cities; ++from) {
        if (!prefix[from]) continue;
        for (const auto edge : graph[from]) {
            if (suffix[edge.to]) {
                cheapest = std::min(cheapest, *prefix[from] + edge.weight / 2 + *suffix[edge.to]);
            }
        }
    }
    std::cout << cheapest << '\n';
}
