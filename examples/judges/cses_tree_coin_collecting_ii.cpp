// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <vector>
#include <utility>

#include "trees/marked_tree_queries.hpp"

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

    std::size_t n, q;
    std::cin >> n >> q;
    std::vector<std::size_t> marks;
    for (std::size_t i = 0; i < n; ++i) {
        int coin;
        std::cin >> coin;
        if (coin == 1) marks.push_back(i);
    }

    cp::AdjacencyList graph(n);
    for (std::size_t i = 0; i + 1 < n; ++i) {
        const auto [a, b] = read_edge();
        graph[a].push_back(b);
        graph[b].push_back(a);
    }
    const cp::VisitAllMarkedTreeVertices queries(graph, marks);
    while (q-- > 0) {
        const auto [a, b] = read_edge();
        std::cout << queries.distance(a, b) << '\n';
    }
}
