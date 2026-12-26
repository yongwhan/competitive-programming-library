// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstddef>
#include <iostream>
#include <vector>

#include "graphs/shortest_paths.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t vertices, edges;
    if (!(std::cin >> vertices >> edges)) {
        return 0;
    }
    std::vector<std::vector<cp::WeightedEdge>> graph(vertices);
    for (std::size_t i = 0; i < edges; ++i) {
        std::size_t from;
        cp::WeightedEdge edge{};
        std::cin >> from >> edge.to >> edge.weight;
        --edge.to;
        graph[from - 1].push_back(edge);
    }

    const auto distance = cp::shortest_paths(graph, 0);
    std::vector<std::size_t> order;
    for (std::size_t vertex = 0; vertex < vertices; ++vertex) {
        if (distance[vertex]) {
            order.push_back(vertex);
        }
    }
    std::sort(order.begin(), order.end(), [&](std::size_t a, std::size_t b) {
        return *distance[a] < *distance[b];
    });

    constexpr int modulus = 1000000007;
    std::vector<int> ways(vertices);
    std::vector<std::size_t> fewest(vertices, vertices), most(vertices);
    ways[0] = 1;
    fewest[0] = 0;
    for (std::size_t from : order) {
        for (const auto& edge : graph[from]) {
            const auto to = edge.to;
            if (!distance[to] || *distance[to] <= *distance[from] ||
                *distance[to] - *distance[from] != edge.weight) {
                continue;
            }
            ways[to] = (ways[to] + ways[from]) % modulus;
            fewest[to] = std::min(fewest[to], fewest[from] + 1);
            most[to] = std::max(most[to], most[from] + 1);
        }
    }

    // The judge guarantees that the destination is reachable.
    std::cout << *distance.back() << ' ' << ways.back() << ' '
              << fewest.back() << ' ' << most.back() << '\n';
}
