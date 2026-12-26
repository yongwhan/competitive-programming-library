// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>

#include "graphs/dominator_tree.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t count, edges, source;
    if (!(std::cin >> count >> edges >> source)) {
        return 0;
    }
    cp::AdjacencyList graph(count);
    for (std::size_t i = 0; i < edges; ++i) {
        std::size_t from, to;
        std::cin >> from >> to;
        graph[from].push_back(to);
    }

    const auto parent = cp::dominator_tree(graph, source);
    for (std::size_t i = 0; i < parent.size(); ++i) {
        if (i != 0) {
            std::cout << ' ';
        }
        if (parent[i]) {
            std::cout << *parent[i];
        } else {
            std::cout << -1;
        }
    }
    std::cout << '\n';
}
