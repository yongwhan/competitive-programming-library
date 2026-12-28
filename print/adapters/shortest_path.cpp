// SPDX-License-Identifier: MIT
#include <algorithm>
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

    const auto distance = cp::shortest_paths(graph, source);
    if (!distance[target]) {
        std::cout << "-1\n";
        return 0;
    }

    // Traverse tight edges and record only first visits, including across zero-weight cycles.
    std::vector<std::size_t> parent(vertices, vertices);
    std::vector<std::size_t> ready{source};
    parent[source] = source;
    for (std::size_t i = 0; i < ready.size() && parent[target] == vertices; ++i) {
        const auto from = ready[i];
        for (const auto& edge : graph[from]) {
            if (parent[edge.to] == vertices && distance[edge.to] &&
                *distance[edge.to] >= *distance[from] &&
                *distance[edge.to] - *distance[from] == edge.weight) {
                parent[edge.to] = from;
                ready.push_back(edge.to);
            }
        }
    }
    std::vector<std::size_t> path{target};
    while (path.back() != source) {
        path.push_back(parent[path.back()]);
    }
    std::reverse(path.begin(), path.end());
    std::cout << *distance[target] << ' ' << path.size() - 1 << '\n';
    for (std::size_t i = 1; i < path.size(); ++i) {
        std::cout << path[i - 1] << ' ' << path[i] << '\n';
    }
}
