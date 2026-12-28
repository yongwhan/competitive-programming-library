// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <vector>
#include <utility>

#include "trees/tree_isomorphism.hpp"

namespace {

std::pair<std::size_t, std::size_t> read_edge() {
    std::size_t a, b;
    std::cin >> a >> b;
    return {a - 1, b - 1};
}

cp::AdjacencyList read_tree(std::size_t n) {
    cp::AdjacencyList graph(n);
    for (std::size_t i = 0; i + 1 < n; ++i) {
        const auto [a, b] = read_edge();
        graph[a].push_back(b);
        graph[b].push_back(a);
    }
    return graph;
}

}  // namespace

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t tests;
    std::cin >> tests;
    while (tests-- > 0) {
        std::size_t n;
        std::cin >> n;
        const auto first = read_tree(n);
        const auto second = read_tree(n);
        std::cout << (cp::rooted_tree_isomorphic(first, 0, second, 0) ? "YES\n" : "NO\n");
    }
}
