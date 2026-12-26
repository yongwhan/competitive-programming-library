// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstddef>
#include <iostream>
#include <vector>

#include "graphs/bellman_ford.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t vertices, edges, source;
    if (!(std::cin >> vertices >> edges >> source)) {
        return 0;
    }
    std::vector<cp::BellmanFordEdge> graph(edges);
    for (auto& edge : graph) {
        std::cin >> edge.from >> edge.to >> edge.weight;
    }

    const auto result = cp::bellman_ford(vertices, graph, source);
    if (std::any_of(result.negative_infinite.begin(), result.negative_infinite.end(),
                    [](bool affected) { return affected; })) {
        std::cout << "NEGATIVE CYCLE\n";
        return 0;
    }
    for (const auto& distance : result.distance) {
        if (distance) {
            std::cout << *distance << '\n';
        } else {
            std::cout << "INF\n";
        }
    }
}
