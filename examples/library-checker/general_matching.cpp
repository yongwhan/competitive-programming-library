// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>

#include "graphs/blossom_matching.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t vertices, edges;
    if (!(std::cin >> vertices >> edges)) {
        return 0;
    }
    cp::AdjacencyList graph(vertices);
    for (std::size_t i = 0; i < edges; ++i) {
        std::size_t u, v;
        std::cin >> u >> v;
        graph[u].push_back(v);
        graph[v].push_back(u);
    }

    const auto mate = cp::blossom_matching(graph);
    std::size_t count = 0;
    for (std::size_t u = 0; u < vertices; ++u) {
        if (u < mate[u] && mate[u] < vertices) {
            ++count;
        }
    }
    std::cout << count << '\n';
    for (std::size_t u = 0; u < vertices; ++u) {
        if (u < mate[u] && mate[u] < vertices) {
            std::cout << u << ' ' << mate[u] << '\n';
        }
    }
}
