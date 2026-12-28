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

    std::size_t n, m, q;
    std::cin >> n >> m >> q;

    cp::AdjacencyList graph(n);
    for (std::size_t i = 0; i < m; ++i) {
        const auto [a, b] = read_edge();
        graph[a].push_back(b);
        graph[b].push_back(a);
    }

    std::vector<cp::LengthWalkQuery> queries;
    queries.reserve(q);
    while (q-- > 0) {
        const auto [a, b] = read_edge();
        int length;
        std::cin >> length;
        queries.push_back({a, b, length});
    }
    for (bool result : cp::exact_length_walks(graph, queries)) std::cout << (result ? "YES\n" : "NO\n");
}
