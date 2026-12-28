// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <vector>

#include "graphs/unweighted_graph.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t levels, teleporters;
    if (!(std::cin >> levels >> teleporters)) return 0;
    cp::AdjacencyList graph(levels);
    for (std::size_t i = 0; i < teleporters; ++i) {
        std::size_t from, to;
        std::cin >> from >> to;
        graph[from - 1].push_back(to - 1);
    }
    const auto order = cp::topological_order(graph);
    std::vector<int> ways(levels);
    ways[0] = 1;
    constexpr int mod = 1'000'000'007;
    for (const auto from : *order) {
        for (const auto to : graph[from]) {
            ways[to] += ways[from];
            if (ways[to] >= mod) ways[to] -= mod;
        }
    }
    std::cout << ways.back() << '\n';
}
