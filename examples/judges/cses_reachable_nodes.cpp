// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>

#include "graphs/blocked_reachability.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, m;
    if (!(std::cin >> n >> m)) return 0;
    cp::AdjacencyList graph(n);
    for (std::size_t i = 0; i < m; ++i) {
        std::size_t from, to;
        std::cin >> from >> to;
        graph[from - 1].push_back(to - 1);
    }
    const auto answers = cp::dag_reachable_vertex_counts(graph);
    for (std::size_t i = 0; i < n; ++i) std::cout << answers[i] << (i + 1 == n ? '\n' : ' ');
}
