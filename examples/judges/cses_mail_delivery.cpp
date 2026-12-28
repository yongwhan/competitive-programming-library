// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include "graphs/undirected_euler_vertices.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t n, m;
    if (!(std::cin >> n >> m)) {
        return 0;
    }
    cp::EulerAdjacency graph(n);
    for (std::size_t e = 0; e < m; ++e) {
        std::size_t u, v;
        std::cin >> u >> v;
        --u;
        --v;
        graph[u].emplace_back(v, e);
        graph[v].emplace_back(u, e);
    }
    const auto tour = cp::undirected_euler_vertices(graph, m, 0);
    if (tour.empty() || tour.front() != tour.back()) {
        std::cout << "IMPOSSIBLE\n";
    } else {
        for (std::size_t i = 0; i < tour.size(); ++i) {
            if (i) {
                std::cout << ' ';
            }
            std::cout << tour[i] + 1;
        }
        std::cout << '\n';
    }
}
