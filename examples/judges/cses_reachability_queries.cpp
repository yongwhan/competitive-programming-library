// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <utility>
#include <vector>

#include "graphs/blocked_reachability.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, m;
    std::size_t q;
    if (!(std::cin >> n >> m >> q)) return 0;
    cp::AdjacencyList graph(n);
    for (std::size_t i = 0; i < m; ++i) {
        std::size_t from, to;
        std::cin >> from >> to;
        graph[from - 1].push_back(to - 1);
    }
    std::vector<std::pair<std::size_t, std::size_t>> queries(q);
    for (auto& [from, to] : queries) {
        std::cin >> from >> to;
        --from;
        --to;
    }
    for (bool reachable : cp::directed_reachability_queries(graph, queries)) {
        std::cout << (reachable ? "YES\n" : "NO\n");
    }
}
