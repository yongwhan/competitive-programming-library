// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <vector>

#include "graphs/shortest_paths.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t vertices, edges, source, target;
    if (!(std::cin >> vertices >> edges >> source >> target)) {
        return 0;
    }
    std::vector<std::vector<cp::WeightedEdge>> graph(vertices);
    for (std::size_t i = 0; i < edges; ++i) {
        std::size_t from;
        cp::WeightedEdge edge{};
        std::cin >> from >> edge.to >> edge.weight;
        graph[from].push_back(edge);
    }

    const auto result = cp::shortest_paths_with_predecessors(graph, source);
    if (!result.distance[target]) {
        std::cout << "-1\n";
        return 0;
    }
    const auto path = result.path_to(target);
    std::cout << *result.distance[target] << ' ' << path.size() - 1 << '\n';
    for (std::size_t i = 1; i < path.size(); ++i) {
        std::cout << path[i - 1] << ' ' << path[i] << '\n';
    }
}
