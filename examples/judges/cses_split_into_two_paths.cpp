// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <vector>
#include <utility>

#include "graphs/advanced_unweighted.hpp"

namespace {

std::pair<std::size_t, std::size_t> read_edge() {
    std::size_t a, b;
    std::cin >> a >> b;
    return {a - 1, b - 1};
}

}  // namespace

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, m;
    std::cin >> n >> m;

    cp::AdjacencyList graph(n);
    for (std::size_t i = 0; i < m; ++i) {
        const auto [a, b] = read_edge();
        graph[a].push_back(b);
    }
    const auto paths = cp::split_into_two_dag_paths(graph);
    if (!paths) {
        std::cout << "NO\n";
        return 0;
    }
    std::cout << "YES\n";
    for (const auto& path : *paths) {
        std::cout << path.size();
        for (auto v : path) std::cout << ' ' << v + 1;
        std::cout << '\n';
    }
}
