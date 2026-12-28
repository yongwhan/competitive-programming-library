// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>

#include "graphs/strongly_connected_components.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t planets, routes;
    if (!(std::cin >> planets >> routes)) return 0;
    cp::AdjacencyList graph(planets);
    for (std::size_t i = 0; i < routes; ++i) {
        std::size_t from, to;
        std::cin >> from >> to;
        graph[from - 1].push_back(to - 1);
    }
    const auto components = cp::strongly_connected_components(graph);
    std::cout << components.count << '\n';
    for (std::size_t i = 0; i < planets; ++i) {
        std::cout << components.component[i] + 1 << (i + 1 == planets ? '\n' : ' ');
    }
}
