// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <vector>
#include <utility>

#include "graphs/connectivity_augmentation.hpp"

namespace {

std::pair<std::size_t, std::size_t> read_edge() {
    std::size_t a, b;
    std::cin >> a >> b;
    return {a - 1, b - 1};
}

template<class Range>
void print_edges(const Range& edges) {
    for (const auto& [a, b] : edges) std::cout << a + 1 << ' ' << b + 1 << '\n';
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
    const auto edges = cp::strongly_connected_augmentation(graph);
    std::cout << edges.size() << '\n';
    print_edges(edges);
}
