// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <vector>

#include "graphs/bellman_ford.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t vertices, arcs, queries, source;
    bool first_case = true;
    while (std::cin >> vertices >> arcs >> queries >> source && vertices != 0) {
        std::vector<cp::BellmanFordEdge> edges(arcs);
        for (auto& edge : edges) std::cin >> edge.from >> edge.to >> edge.weight;
        const auto result = cp::bellman_ford(vertices, edges, source);
        if (!first_case) std::cout << '\n';
        first_case = false;
        while (queries--) {
            std::size_t target;
            std::cin >> target;
            if (result.negative_infinite[target]) std::cout << "-Infinity\n";
            else if (result.distance[target]) std::cout << *result.distance[target] << '\n';
            else std::cout << "Impossible\n";
        }
    }
}
