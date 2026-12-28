// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>

#include "graphs/unweighted_graph.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t cities, flights;
    if (!(std::cin >> cities >> flights)) {
        return 0;
    }
    cp::AdjacencyList graph(cities);
    for (std::size_t i = 0; i < flights; ++i) {
        std::size_t from, to;
        std::cin >> from >> to;
        graph[from - 1].push_back(to - 1);
    }
    const auto route = cp::dag_longest_path(graph, 0, cities - 1);
    if (!route || route->empty()) {
        std::cout << "IMPOSSIBLE\n";
        return 0;
    }
    std::cout << route->size() << '\n';
    for (std::size_t i = 0; i < route->size(); ++i) {
        if (i != 0) {
            std::cout << ' ';
        }
        std::cout << (*route)[i] + 1;
    }
    std::cout << '\n';
}
