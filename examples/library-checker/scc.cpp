// SPDX-License-Identifier: MIT
#include <iostream>

#include "graphs/strongly_connected_components.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t vertices, edges;
    if (!(std::cin >> vertices >> edges)) {
        return 0;
    }
    cp::AdjacencyList graph(vertices);
    for (std::size_t i = 0; i < edges; ++i) {
        std::size_t from, to;
        std::cin >> from >> to;
        graph[from].push_back(to);
    }
    const auto result = cp::strongly_connected_components(graph);
    cp::AdjacencyList groups(result.count);
    for (std::size_t i = 0; i < vertices; ++i) {
        groups[result.component[i]].push_back(i);
    }
    std::cout << groups.size() << '\n';
    for (const auto& group : groups) {
        std::cout << group.size();
        for (const auto vertex : group) {
            std::cout << ' ' << vertex;
        }
        std::cout << '\n';
    }
}
