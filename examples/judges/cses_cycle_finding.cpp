// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "graphs/bellman_ford.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t vertices, count;
    if (!(std::cin >> vertices >> count)) return 0;
    std::vector<cp::BellmanFordEdge> edges;
    edges.reserve(count);
    for (std::size_t i = 0; i < count; ++i) {
        std::size_t from, to;
        std::int64_t weight;
        std::cin >> from >> to >> weight;
        edges.push_back({from - 1, to - 1, weight});
    }

    // All vertices start at zero to detect cycles in disconnected components.
    std::vector<std::int64_t> distance(vertices);
    std::vector<std::size_t> previous(vertices);
    auto changed = vertices;
    for (std::size_t pass = 0; pass < vertices; ++pass) {
        changed = vertices;
        for (const auto edge : edges) {
            const auto candidate = distance[edge.from] + edge.weight;
            if (candidate < distance[edge.to]) {
                distance[edge.to] = candidate;
                previous[edge.to] = edge.from;
                changed = edge.to;
            }
        }
        if (changed == vertices) {
            std::cout << "NO\n";
            return 0;
        }
    }
    for (std::size_t i = 0; i < vertices; ++i) changed = previous[changed];
    std::vector<std::size_t> cycle{changed};
    for (auto v = previous[changed]; v != changed; v = previous[v]) cycle.push_back(v);
    cycle.push_back(changed);
    std::reverse(cycle.begin(), cycle.end());
    std::cout << "YES\n";
    for (std::size_t i = 0; i < cycle.size(); ++i) {
        std::cout << cycle[i] + 1 << (i + 1 == cycle.size() ? '\n' : ' ');
    }
}
