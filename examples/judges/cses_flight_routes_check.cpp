// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstddef>
#include <iostream>

#include "graphs/strongly_connected_components.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t cities, flights;
    if (!(std::cin >> cities >> flights)) return 0;
    cp::AdjacencyList graph(cities);
    for (std::size_t i = 0; i < flights; ++i) {
        std::size_t from, to;
        std::cin >> from >> to;
        graph[from - 1].push_back(to - 1);
    }
    const auto components = cp::strongly_connected_components(graph);
    if (components.count == 1) {
        std::cout << "YES\n";
    } else {
        const auto [first, last] = std::minmax_element(
            components.component.begin(), components.component.end());
        // Edges between components only go from smaller IDs to larger IDs.
        std::cout << "NO\n" << last - components.component.begin() + 1 << ' '
                  << first - components.component.begin() + 1 << '\n';
    }
}
