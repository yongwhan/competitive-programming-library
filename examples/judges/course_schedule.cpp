// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>

#include "graphs/unweighted_graph.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t courses, rules;
    if (!(std::cin >> courses >> rules)) {
        return 0;
    }
    cp::AdjacencyList graph(courses);
    for (std::size_t i = 0; i < rules; ++i) {
        std::size_t from, to;
        std::cin >> from >> to;
        graph[from - 1].push_back(to - 1);
    }
    const auto order = cp::topological_order(graph);
    if (!order) {
        std::cout << "IMPOSSIBLE\n";
        return 0;
    }
    for (std::size_t i = 0; i < order->size(); ++i) {
        if (i != 0) {
            std::cout << ' ';
        }
        std::cout << (*order)[i] + 1;
    }
    std::cout << '\n';
}
