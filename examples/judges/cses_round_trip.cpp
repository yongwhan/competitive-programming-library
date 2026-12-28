// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>

#include "graphs/unweighted_graph.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t cities, routes;
    if (!(std::cin >> cities >> routes)) return 0;
    constexpr bool directed = false;
    cp::AdjacencyList graph(cities);
    for (std::size_t i = 0; i < routes; ++i) {
        std::size_t from, to;
        std::cin >> from >> to;
        graph[from - 1].push_back(to - 1);
        if (!directed) graph[to - 1].push_back(from - 1);
    }
    const auto cycle = cp::find_graph_cycle(graph, directed);
    if (cycle.empty()) {
        std::cout << "IMPOSSIBLE\n";
        return 0;
    }
    std::cout << cycle.size() << '\n';
    for (std::size_t i = 0; i < cycle.size(); ++i) {
        std::cout << cycle[i] + 1 << (i + 1 == cycle.size() ? '\n' : ' ');
    }
}
